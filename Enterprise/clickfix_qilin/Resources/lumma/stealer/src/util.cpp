/*
 * This file implements various supporting utility functionality.
 */

#include "util.hpp"

// Writes buffer to specified file.
// Note that the file handle is only compatible with Nt/Zw functions
DWORD WriteFileBytes(func_pointers* fp, HANDLE h_file, char* buffer, DWORD buffer_len) {
    char* p_seek_buffer = buffer;
    ULONG_PTR remaining_bytes = buffer_len;
    ULONG_PTR bytes_written;
    gatekeeper::LARGE_INTEGER64 write_byte_offset;
    write_byte_offset.LowPart = FILE_USE_FILE_POINTER_POSITION;
    write_byte_offset.HighPart = -1;
    while (remaining_bytes > 0) {
        gatekeeper::IO_STATUS_BLOCK64 io_write_status;
        NTSTATUS status = fp->fp_ZwWriteFile(
            h_file,
            NULL,
            NULL,
            NULL,
            &io_write_status,
            p_seek_buffer,
            remaining_bytes,
            &write_byte_offset,
            NULL
        );
        if (!NT_SUCCESS(status)) {
            DWORD result = fp->fp_RtlNtStatusToDosError(status);
            return result;
        }

        bytes_written = io_write_status.Information;
        p_seek_buffer += bytes_written;
        remaining_bytes -= bytes_written;
    }
    return ERROR_SUCCESS;
}

// Position-independent implementation of memcpy
void pi_memcpy(void* dst, const void* src, size_t n) {
    char* c_src = (char*)src;
    char* c_dst = (char*)dst;
    for (size_t i = 0; i < n; i++) {
        c_dst[i] = c_src[i];
    }
}

// Position-independent implementation of memset
void pi_memset(void* dst, unsigned char a, size_t n) {
    unsigned char* c_dst = (unsigned char*)dst;
    for (size_t i = 0; i < n; i++) {
        c_dst[i] = a;
    }
}

// Crude position-independent implementation of towlower. Only for A-Z range
wchar_t pi_towlower(const wchar_t c) {
    if (c >= L'A' && c <= L'Z') {
        return c + (L'a' - L'A');
    }
    return c;
}

// Returns true if strings and b are equal for the first n
// characters, or if both strings have smaller length and are still equal.
bool strneq(const char* a, const char* b, size_t n) {
    if (a == nullptr) {
        return b == nullptr;
    } else if (b == nullptr) {
        return a == nullptr;
    }
    for (size_t i = 0; i < n; i++) {
        if (a[i] == '\0') {
            return b[i] == '\0';
        } else if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

// Concatenates to_add to dst, with n_char_dst indicating the size of dst buf in wchar_t
// and thus limiting the concatenation.
// Assumes to_add and dst are null-terminated.
void ConcatWStrn(wchar_t* dst, const wchar_t* to_add, size_t n_char_dst) {
    size_t curr_index = 0;
    for (int i = 0; dst[i] != L'\0'; i++) {
        curr_index++;
    }
    
    for (int i = 0; to_add[i] != L'\0' && curr_index < n_char_dst; i++) {
        dst[curr_index++] = to_add[i];
    }
    if (curr_index < n_char_dst) {
        dst[curr_index] = L'\0';
    } else {
        dst[n_char_dst - 1] = L'\0';
    }
    return;
}

// concatenates a and b and puts result in dst (starting at beginning)
// without modifying original strings.
// n_char_dst is size of dst buf in wchar_t.
// assumes a and b are null-terminated
void ConcatWStrn(wchar_t* dst, const wchar_t* a, const wchar_t* b, size_t n_char_dst) {
    if (n_char_dst > 0) {
        dst[0] = L'\0';
        ConcatWStrn(dst, a, n_char_dst);
        ConcatWStrn(dst, b, n_char_dst);
    }
}

// Combines a and b with a backslash path separator in between and
// writes the result to dst.
// n_char_dst is size of dst buf in wchar_t.
// assumes a and b are null-terminated
void ConcatPathn(wchar_t* dst, const wchar_t* a, const wchar_t* b, size_t n_char_dst) {
    ConcatWStrn(dst, a, L"\\", n_char_dst);
    ConcatWStrn(dst, b, n_char_dst);
}

// Strips the last path component of the provided path, unless the last
// component is already the root directory.
// Assumes path is null-terminated.
// E.g. L"C:\\path\\file" becomes L"C:\\path".
void RemoveLastPathComponent(wchar_t* path) {
    int first_sep_index = -1;
    int last_sep_index = -1;
    for (int i = 0; path[i] != L'\0'; i++) {
        if (path[i] == L'\\') {
            last_sep_index = i;
            if (first_sep_index < 0) {
                first_sep_index = i;
            }
        }
    }
    if (last_sep_index >= 0) {
        if (last_sep_index == first_sep_index) {
            // Maintain root directory
            path[first_sep_index + 1] = L'\0';
        } else {
            path[last_sep_index] = L'\0';
        }
    }
}

// Converts narrow string src to wide string dst for up to n_char_dst characters.
// n_char_dst is size of dst buf in wchar_t.
// assumes src is null-terminated
void NarrowToWide(const char* src, wchar_t* dst, size_t n_char_dst) {
    char* curr_dst = reinterpret_cast<char*>(dst);
    int i = 0;
    for (; src[i] != '\0' && i < n_char_dst; i++) {
        curr_dst[2*i] = src[i];
        curr_dst[2*i + 1] = '\0';
    }
    if (i < n_char_dst) {
        dst[i] = L'\0';
    } else {
        dst[n_char_dst - 1] = L'\0';
    }
    return;
}

// Converts wide string src to narrow string dst for up to n_char_dst characters.
// assumes src is null-terminated
void WideToNarrow(const wchar_t* src, char* dst, size_t n_char_dst) {
    const char* p_char_src = reinterpret_cast<const char*>(src);
    int i = 0;
    for (; p_char_src[i*2] != '\0' && i < n_char_dst; i++) {
        dst[i] = p_char_src[i*2];
    }
    if (i < n_char_dst) {
        dst[i] = '\0';
    } else {
        dst[n_char_dst - 1] = '\0';
    }
    return;
}

// Creates all directories in path if they don't already exist
// Returns ERROR_SUCCESS on success, otherwise error code.
DWORD CreateDirectories(func_pointers* fp, const wchar_t* path) {
    DWORD result;
    if (IsDirectory(fp, path, &result)) {
        // Already exists, no need to create it
        return ERROR_SUCCESS;
    } else if (result == ERROR_PATH_EXISTS_AS_FILE) {
        // Path exists as a file
        return ERROR_PATH_EXISTS_AS_FILE;
    } else if (result != ERROR_PATH_NOT_FOUND && result != ERROR_FILE_NOT_FOUND) {
        // Failed to check path
        return result;
    }
    wchar_t curr;
    wchar_t buf[256];
    int i_buf = 0;

    for (int i = 0; ; i++) {
        curr = path[i];

        // start creating/checking after NT and drive prefix "\??\C:\"
        if (i > 6 && (curr == L'\\' || curr == L'\0')) {
            // Check next dir segment
            buf[i_buf] = L'\0';
            if (i_buf > 0 && !IsDirectory(fp, buf, &result)) {
                if (result == ERROR_PATH_EXISTS_AS_FILE) {
                    // Path exists as a file
                    return ERROR_PATH_EXISTS_AS_FILE;
                } else if (result != ERROR_PATH_NOT_FOUND && result != ERROR_FILE_NOT_FOUND) {
                    // Failed to check path
                    return result;
                }
                // Create directory
                gatekeeper::UNICODE_STRING64 dir_name(buf);
                gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&dir_name);
                gatekeeper::IO_STATUS_BLOCK64 io_status_block;
                gatekeeper::HANDLE64 h_dir;
                NTSTATUS status = fp->fp_ZwCreateFile(
                    &h_dir,
                    FILE_READ_ATTRIBUTES | FILE_WRITE_ATTRIBUTES | SYNCHRONIZE,
                    &obj_attr,
                    &io_status_block,
                    NULL,
                    FILE_ATTRIBUTE_NORMAL,
                    FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                    FILE_CREATE,
                    FILE_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
                    NULL,
                    0
                );
                if (NT_SUCCESS(status)) {
                    if (h_dir != NULL) {
                        fp->fp_ZwClose(h_dir);
                    }
                } else {
                    DWORD result = fp->fp_RtlNtStatusToDosError(status);
                    return result;
                }
            }
            if (curr == L'\0') {
                return ERROR_SUCCESS;
            } 
        }
        buf[i_buf++] = curr;
    }
    return ERROR_SUCCESS;
}

// Returns a pointer to the leaf element in path.
const char* PointerToLeaf(const char* path) {
    int i_last_separator = -1;
    for (int i = 0; path[i] != '\0'; i++) {
        if (path[i] == '\\') {
            i_last_separator = i;
        }
    }
    if (i_last_separator >= 0) {
        return path + i_last_separator + 1;
    }
    return path;
}

// Returns a pointer to the leaf element in path.
const wchar_t* PointerToLeaf(const wchar_t* path) {
    int i_last_separator = -1;
    for (int i = 0; path[i] != L'\0'; i++) {
        if (path[i] == L'\\') {
            i_last_separator = i;
        }
    }
    if (i_last_separator >= 0) {
        return path + i_last_separator + 1;
    }
    return path;
}

// For a given relative path to a directory, writes the primary parent directory path to buf.
// For example, L"my\\long\\path" becomes L"my"
void GetPrimaryDir(wchar_t* buf, const wchar_t* path, size_t n_char_buf) {
    int i = 0;
    for (; i < n_char_buf - 1 && path[i] != L'\0' && path[i] != L'\\'; i++) {
        buf[i] = path[i];
    }
    buf[i] = L'\0';
}

// Returns true if the specified path is for a directory, false otherwise or if an error
// occurred during directory checks. 
// error_code is populated with ERROR_SUCCESS if the path is for a directory,
// ERROR_PATH_EXISTS_AS_FILE if the path is for a file, or some other error
// code if access to the path is denied or some other error occurs during the checks.
bool IsDirectory(func_pointers* fp, const wchar_t* path, PDWORD error_code) {
    gatekeeper::UNICODE_STRING64 nt_path(path);
    gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_path);
    gatekeeper::IO_STATUS_BLOCK64 io_status;
    gatekeeper::HANDLE64 file_handle;

    // Attempt to open as a regular file, not a directory
    NTSTATUS status = fp->fp_ZwCreateFile(
        &file_handle,
        FILE_READ_ATTRIBUTES,
        &obj_attr,
        &io_status,
        NULL,
        FILE_ATTRIBUTE_NORMAL,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        FILE_OPEN,
        FILE_NON_DIRECTORY_FILE, // fail if directory
        NULL,
        0
    );
    if (status == STATUS_FILE_IS_A_DIRECTORY) {
        *error_code = ERROR_SUCCESS;
        return true;
    } else if (NT_SUCCESS(status)) {
        // Target path is file, not directory
        fp->fp_ZwClose(file_handle);
        *error_code = ERROR_PATH_EXISTS_AS_FILE;
        return false;
    } else {
        // Failure - DNE or access denied
        *error_code = fp->fp_RtlNtStatusToDosError(status);
        return false;
    }
}

// Performs case-insensitive wide string comparison
bool wstrieq(const wchar_t* a, const wchar_t* b) {
    if (a == nullptr) {
        return b == nullptr;
    } else if (b == nullptr) {
        return a == nullptr;
    }
    for (size_t i = 0; ; i++) {
        if (a[i] == L'\0') {
            return b[i] == L'\0';
        } else if (pi_towlower(a[i]) != pi_towlower(b[i])) {
            return false;
        }
    }
    return true;
}

// Returns pointer to substr (case-sensitive). Assumes both strings are null-terminated
const char* PointerToSubstr(const char* str, const char* substr) {
    if (substr[0] == '\0') {
        // always consider empty string to be a substring of another string
        return str;
    }
    if (str[0] == '\0') {
        // empty string cannot have any non-empty substring
        return nullptr;
    }
    for (int i = 0; str[i] != '\0'; i++) {
        for (int j = 0; ; j++) {
            if (substr[j] == '\0') {
                // reached end of substring
                return str + i;
            }
            if (str[i+j] == L'\0') {
                return nullptr;
            }
            if (substr[j] != str[i+j]) {
                break;
            }
        }
    }
    return nullptr;
}

// Checks if substr is a substring of str, case-insensitive.
// Assumes both strings are null-terminated
bool IsSubstringi(const wchar_t* str, const wchar_t* substr) {
    if (substr[0] == L'\0') {
        // always consider empty string to be a substring of another string
        return true;
    }
    if (str[0] == L'\0') {
        // empty string cannot have any non-empty substring
        return false;
    }
    for (int i = 0; str[i] != L'\0'; i++) {
        for (int j = 0; ; j++) {
            if (substr[j] == L'\0') {
                // reached end of substring
                return true;
            }
            if (str[i+j] == L'\0') {
                return false;
            }
            if (pi_towlower(substr[j]) != pi_towlower(str[i+j])) {
                break;
            }
        }
    }
    return false;
}

// Checks if str starts with the first n characters of substr or the entire
// substr, whichever comes first. Performs case-insensitive comparisons.
bool StartsWith_ni(const wchar_t* str, const wchar_t* substr, size_t n) {
    if (n == 0 || substr[0] == L'\0') {
        return true;
    }
    if (str[0] == L'\0') {
        // empty string cannot start with any non-empty substring
        return false;
    }
    for (int i = 0; i < n && substr[i] != L'\0'; i++) {
        if (str[i] == L'\0' || pi_towlower(str[i]) != pi_towlower(substr[i])) {
            return false;
        }
    }
    return true;
}

// Checks if str ends with substr.
// assumes both are null-terminated
bool EndsWith_i(const wchar_t* str, const wchar_t* substr) {
    if (substr[0] == L'\0') {
        return true;
    }
    if (str[0] == L'\0') {
        // empty string cannot end with any non-empty substring
        return false;
    }
    int substr_len = wcslen(substr);
    int str_len = wcslen(str);
    if (str_len < substr_len) {
        return false;
    }
    return wstrieq(str + (str_len - substr_len), substr);
}

/*
 * Returns true if the name matches the search term (case-insensitive), false otherwise.
 * If the term is just an asterisk, then it is an automatic match.
 * If the term starts with, ends with, or contains an asterisk in the middle,
 * then the asterisk acts as a wildcard.
 * If the term is just a word without a file extension, then the term
 * must be a substring of the name.
 * If the term is a file name (with extension), then the term must be an exact
 * case-insensitive match
 * Assumes name and term are non-empty and are null-terminated.
 */
bool FileNameMatchesSearchTerm(const wchar_t* name, const wchar_t* term) {
    if (term[0] == L'\0' || name[0] == L'\0') {
        return false;
    }

    if (wstrieq(term, L"*")) {
        // catch-all wildcard
        return true;
    }

    // get index of asterisk and the last dot, if the term has them
    int i_asterisk = -1;
    int i_dot = -1;
    int i;
    for (i = 0; term[i] != L'\0'; i++) {
        if (term[i] == L'*') {
            i_asterisk = i;
        } else if (term[i] == L'.') {
            i_dot = i;
        }
    }
    int term_len = i;

    if (i_asterisk == 0) {
        // name must end with the term (skip the asterisk)
        return EndsWith_i(name, term + 1);
    } else if (i_asterisk < 0) {
        // no asterisk in term. if it's a filename (with extension) then
        // treat as exact case-insensitive match. otherwise, do substring
        // match
        if (i_dot >= 0) {
            return wstrieq(name, term);
        } else {
            return IsSubstringi(name, term);
        }
    } else if (i_asterisk == term_len - 1) {
        // term ends in asterisk - name must start with the term
        return StartsWith_ni(name, term, i_asterisk);
    } else {
        // middle char is asterisk
        return StartsWith_ni(name, term, i_asterisk) && EndsWith_i(name, term + i_asterisk + 1);
    }
}

// Writes the path to the current directory (in NT format) to buf, for up to n characters.
// n is size of buf in wchar_t.
// Returns ERROR_SUCCESS on success, otherwise ERROR_FAIL_GET_CURR_DIR.
DWORD GetCurrNtDir(func_pointers* fp, wchar_t* buf, size_t n) {
    pi_memset(buf, 0, sizeof(buf) * sizeof(wchar_t));
    buf[0] = L'\\'; // Add NT path prefix
    buf[1] = L'?';
    buf[2] = L'?';
    buf[3] = L'\\';
    ULONG buf_size = (n*sizeof(wchar_t)) - (sizeof(wchar_t)*4);
    ULONG result_len = fp->fp_RtlGetCurrentDirectory_U(buf_size, buf + 4);
    if (result_len > 0 && result_len < buf_size) {
        return ERROR_SUCCESS;
    } else {
        return ERROR_FAIL_GET_CURR_DIR;
    }
}

// Implements CopyFileW using Zw* functions 
DWORD CopyFileNative(func_pointers* fp, const wchar_t* src, const wchar_t* dst, void* buf, size_t buf_size) {
    DWORD result = ERROR_SUCCESS;
    gatekeeper::HANDLE64 h_src;
    gatekeeper::HANDLE64 h_dst;
    
    do {
        // Open src file
        gatekeeper::UNICODE_STRING64 src_path(src);
        gatekeeper::OBJECT_ATTRIBUTES64 src_obj_attr(&src_path);
        gatekeeper::IO_STATUS_BLOCK64 open_src_io_status;
        NTSTATUS status = fp->fp_ZwCreateFile(
            &h_src,
            FILE_GENERIC_READ,
            &src_obj_attr,
            &open_src_io_status,
            NULL,
            FILE_ATTRIBUTE_NORMAL,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            FILE_OPEN, // open existing only
            FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
            NULL,
            0
        );
        if (!NT_SUCCESS(status)) {
            result = fp->fp_RtlNtStatusToDosError(status);
            break;
        }
    
        // Open dst file
        gatekeeper::UNICODE_STRING64 dst_path(dst);
        gatekeeper::OBJECT_ATTRIBUTES64 dst_obj_attr(&dst_path);
        gatekeeper::IO_STATUS_BLOCK64 open_dst_io_status;
        status = fp->fp_ZwCreateFile(
            &h_dst,
            FILE_GENERIC_WRITE,
            &dst_obj_attr,
            &open_dst_io_status,
            NULL,
            FILE_ATTRIBUTE_NORMAL,
            FILE_SHARE_WRITE,
            FILE_OVERWRITE_IF, // always create and overwrite
            FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
            NULL,
            0
        );
        if (!NT_SUCCESS(status)) {
            result = fp->fp_RtlNtStatusToDosError(status);
            break;
        }

        // Read from src and write to dst until EOF
        gatekeeper::LARGE_INTEGER64 read_offset;
        while (true) {
            read_offset.LowPart = FILE_USE_FILE_POINTER_POSITION;
            read_offset.HighPart = -1;
            gatekeeper::IO_STATUS_BLOCK64 read_io_status;
            status = fp->fp_ZwReadFile(
                h_src,
                NULL,
                NULL,
                NULL,
                &read_io_status,
                buf,
                buf_size,
                &read_offset,
                NULL
            );
            if (status == STATUS_END_OF_FILE) {
                break;
            } else if (!NT_SUCCESS(status)) {
                result = fp->fp_RtlNtStatusToDosError(status);
                break;
            }

            if (read_io_status.Information == 0) {
                break;
            }
            result = WriteFileBytes(fp, h_dst, reinterpret_cast<char*>(buf), read_io_status.Information);
            if (result != ERROR_SUCCESS) {
                break;
            }
        }

        // Flush dest file
        gatekeeper::IO_STATUS_BLOCK64 flush_io_status;
        status = fp->fp_ZwFlushBuffersFile(h_dst, &flush_io_status);
        if (!NT_SUCCESS(status)) {
            result = fp->fp_RtlNtStatusToDosError(status);
            break;
        }
    } while(false);

    // Close handles
    if (HANDLE(h_src) != NULL) {
        fp->fp_ZwClose(h_src);
    }
    if (HANDLE(h_dst) != NULL) {
        fp->fp_ZwClose(h_dst);
    }

    return result;
}
