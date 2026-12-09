/*
 * This file implements encrypted logger functionality
 */

#include "logger.hpp"
#include "util.hpp"

#define _log_with_level(LEVEL) DWORD result; \
    va_list args; \
    va_start(args, fmt); \
    result = _logMsg(ctx, LEVEL, fmt, args); \
    va_end(args); \
    return result

namespace AesLogger {

// Opens the log file and stores the HANDLE in the logger context.
// Returns 0 on success, otherwise an error code
DWORD InitializeLogger(func_pointers* fp, LPCWSTR log_file, BOOL enable_encryption, logger_ctx* ctx) {
    // Set function pointers for logger context
    ctx->fp = fp;
    ctx->initialized = false;

    DWORD result;
    ctx->h_heap = NULL;
    ctx->encoded_buf = NULL;
    ctx->formatting_buf = NULL;

    // Set up logging encryption key
    // (key will be decrypted during encryption routine)
    // key: dd64de116d6b8bd62a433ad936a90341783d170e4f30b383f897a7070acb5e12
    // XOR mask: 95c2d4b8a0f800f8bd15a89085097f8dbe368ef856936838ecd98cf28dd7196e
    if (enable_encryption) {
        ctx->enable_encryption = TRUE;
        unsigned char encrypted_key[PI_AES_KEYLEN] = {
            0x48,0xa6,0x0a,0xa9,0xcd,0x93,0x8b,0x2e,
            0x97,0x56,0x92,0x49,0xb3,0xa0,0x7c,0xcc,
            0xc6,0x0b,0x99,0xf6,0x19,0xa3,0xdb,0xbb,
            0x14,0x4e,0x2b,0xf5,0x87,0x1c,0x47,0x7c
        };
        pi_memcpy(ctx->encryption_key, encrypted_key, PI_AES_KEYLEN);
    } else {
        ctx->enable_encryption = FALSE;
    }
    
    do {
        // Create heap and message buffers
        ctx->h_heap = ctx->fp->fp_HeapCreate(0, LOGGER_HEAP_SIZE, LOGGER_HEAP_SIZE);
        if (ctx->h_heap == NULL) {
            result = ctx->fp->fp_GetLastError();
            break;
        }

        if (ctx->enable_encryption) {
            ctx->encoded_buf = reinterpret_cast<unsigned char*>(ctx->fp->fp_HeapAlloc(ctx->h_heap, HEAP_ZERO_MEMORY, LOG_MSG_MAX_ENCODED_LEN));
            if (ctx->encoded_buf == NULL) {
                result = FAIL_HEAP_ALLOCATION;
                break;
            }
        }

        ctx->formatting_buf = reinterpret_cast<char*>(ctx->fp->fp_HeapAlloc(ctx->h_heap, HEAP_ZERO_MEMORY, LOG_MSG_FORMATTING_BUF_LEN));
        if (ctx->formatting_buf == NULL) {
            result = FAIL_HEAP_ALLOCATION;
            break;
        }
    
        // Open logger file
        gatekeeper::UNICODE_STRING64 nt_log_file_path(log_file);
        gatekeeper::OBJECT_ATTRIBUTES64 obj_attr(&nt_log_file_path);
        gatekeeper::IO_STATUS_BLOCK64 io_status_block;
        NTSTATUS status = ctx->fp->fp_ZwCreateFile(
            &(ctx->h_log_file),
            FILE_GENERIC_WRITE | FILE_GENERIC_READ,
            &obj_attr,
            &io_status_block,
            NULL,
            FILE_ATTRIBUTE_HIDDEN,
            FILE_SHARE_READ,
            FILE_OPEN_IF,
            FILE_NON_DIRECTORY_FILE | FILE_WRITE_THROUGH | FILE_SYNCHRONOUS_IO_NONALERT,
            NULL,
            0
        );
        if (!NT_SUCCESS(status)) {
            result = ctx->fp->fp_RtlNtStatusToDosError(status);
            break;
        }

        // Seek to end of file to append
        gatekeeper::FILE_STANDARD_INFORMATION64 file_info = {0};
        gatekeeper::IO_STATUS_BLOCK64 query_io_status_block;
        status = ctx->fp->fp_ZwQueryInformationFile(
            ctx->h_log_file,
            &query_io_status_block,
            &file_info,
            sizeof(gatekeeper::FILE_STANDARD_INFORMATION64),
            FileStandardInformation // FileStandardInformation
        );
        DWORD file_size = INVALID_FILE_SIZE;
        if (NT_SUCCESS(status)) {
            // only grab the low part since we're not working with huge files
            file_size = file_info.EndOfFile.LowPart;
        } else {
            result = ctx->fp->fp_RtlNtStatusToDosError(status);
            break;
        }
        
        gatekeeper::IO_STATUS_BLOCK64 seek_io_status_block;
        gatekeeper::FILE_POSITION_INFORMATION64 file_pos_info = {0};
        file_pos_info.CurrentByteOffset.LowPart = file_size;
        status = ctx->fp->fp_ZwSetInformationFile(
            ctx->h_log_file,
            &seek_io_status_block,
            &file_pos_info,
            sizeof(gatekeeper::FILE_POSITION_INFORMATION64),
            FilePositionInformation // FilePositionInformation
        );
        if (!NT_SUCCESS(status)) {
            result = ctx->fp->fp_RtlNtStatusToDosError(status);
            break;
        }
        result = ERROR_SUCCESS;
    } while (false);

    if (result != ERROR_SUCCESS) {
        CloseLogger(ctx);
    } else {
        ctx->initialized = true;
    }

    return result;
}

void CloseLogger(logger_ctx* ctx) {
    // clean up heap
    if (ctx->encoded_buf != NULL) {
        ctx->fp->fp_HeapFree(ctx->h_heap, 0, ctx->encoded_buf);
        ctx->encoded_buf = NULL;
    }
    if (ctx->formatting_buf != NULL) {
        ctx->fp->fp_HeapFree(ctx->h_heap, 0, ctx->formatting_buf);
        ctx->formatting_buf = NULL;
    }
    if (ctx->h_heap != NULL) {
        ctx->fp->fp_HeapDestroy(ctx->h_heap);
        ctx->h_heap = NULL;
    }

    // flush and close log file
    gatekeeper::IO_STATUS_BLOCK64 flush_io_status;
    NTSTATUS status = ctx->fp->fp_ZwFlushBuffersFile(ctx->h_log_file, &flush_io_status);
    if (HANDLE(ctx->h_log_file) != NULL) {
        ctx->fp->fp_ZwClose(ctx->h_log_file);
    }

    ctx->initialized = false;
}

DWORD _logMsg(logger_ctx* ctx, const char* log_level, const char* fmt, va_list args) {
    if (ctx == nullptr || !ctx->initialized) {
        return FAILED_LOG_NOT_INIT;
    }
    // Fetch timestamp
    ctx->fp->fp_GetSystemTime(&(ctx->time_buf));
    
    // Logged message format: [LEVEL] [TIMESTAMP] formatted_msg
    // "[%s] [%d-%02d-%02dT%02d:%02d:%02d.%03d] %s";
    char final_fmt[43];
    final_fmt[42] = 0;
    final_fmt[0] = final_fmt[5] = '[';
    final_fmt[1] = final_fmt[6] = final_fmt[9] = final_fmt[14] = '%';
    final_fmt[19] = final_fmt[24] = final_fmt[29] = final_fmt[34] = final_fmt[40] = '%';
    final_fmt[2] = final_fmt[41] = 's';
    final_fmt[3] = final_fmt[38] = ']';
    final_fmt[4] = final_fmt[39] = ' ';
    final_fmt[7] = final_fmt[12] = final_fmt[17] = final_fmt[22] = 'd';
    final_fmt[27] = final_fmt[32] = final_fmt[37] = 'd';
    final_fmt[8] = final_fmt[13] = '-';
    final_fmt[10] = final_fmt[15] = final_fmt[20] = '0';
    final_fmt[25] = final_fmt[30] = final_fmt[35] = '0';
    final_fmt[11] = final_fmt[16] = final_fmt[21] = final_fmt[26] = final_fmt[31] = '2';
    final_fmt[18] = 'T';
    final_fmt[23] = final_fmt[28] = ':';
    final_fmt[33] = '.';
    final_fmt[36] = '3';

    // Format message using second half of buffer, offsetting for encryption IV
    ctx->fp->fp_vsnprintf(
        ctx->formatting_buf + LOG_MSG_MAX_LEN + 1 + PI_AES_BLOCKLEN,
        LOG_MSG_MAX_LEN,
        fmt,
        args
    );

    // Format with timestamp and level using first half of buffer,
    // offsetting for encryption IV
    int formatted_bytes = ctx->fp->fp_snprintf(
        ctx->formatting_buf + PI_AES_BLOCKLEN,
        LOG_MSG_MAX_LEN,
        final_fmt,
        log_level,
        ctx->time_buf.wYear,
        ctx->time_buf.wMonth,
        ctx->time_buf.wDay,
        ctx->time_buf.wHour,
        ctx->time_buf.wMinute,
        ctx->time_buf.wSecond,
        ctx->time_buf.wMilliseconds,

        // starting point of first formatted message
        ctx->formatting_buf + LOG_MSG_MAX_LEN + 1 + PI_AES_BLOCKLEN
    );

    // encrypt and encode
    if (ctx->enable_encryption) {
        unsigned char* iv = reinterpret_cast<unsigned char*>(ctx->formatting_buf);
        NTSTATUS rand_result = ctx->fp->fp_BCryptGenRandom(
            BCRYPT_RNG_ALG_HANDLE,
            iv,
            PI_AES_BLOCKLEN,
            0
        );
        if (rand_result != STATUS_SUCCESS) {
            return (DWORD)rand_result;
        }
        PI_AesCtrCrypt(
            ctx->encryption_key,
            iv,
            iv + PI_AES_BLOCKLEN, // plaintext starts after the IV
            formatted_bytes // length of the previously formatted string
        );
        size_t encoded_len = LOG_MSG_MAX_ENCODED_LEN - 1; // reserve spot for newline
        if (!PI_Base64Encode(
            reinterpret_cast<unsigned char*>(ctx->formatting_buf),
            formatted_bytes + PI_AES_BLOCKLEN,
            ctx->encoded_buf,
            &encoded_len // will contain actual length of encoded string
        )) {
            return FAILED_LOG_ENCODING;
        }
        ctx->encoded_buf[encoded_len] = '\n';

        // Log to file
        return WriteFileBytes(
            ctx->fp,
            ctx->h_log_file,
            reinterpret_cast<char*>(ctx->encoded_buf),
            encoded_len + 1 // include newline
        );
    } else {
        char* start = ctx->formatting_buf + PI_AES_BLOCKLEN;
        start[formatted_bytes] = '\n'; // append newline
        start[formatted_bytes + 1] = 0;

        // Log to file without encrypting/encoding
        return WriteFileBytes(
            ctx->fp,
            ctx->h_log_file,
            start,
            formatted_bytes + 1 // include newline
        );
    }
}

DWORD LogDebug(logger_ctx* ctx, const char* fmt, ...) {
    char level[6];
    level[0] = 'D';
    level[1] = level[0] + 1;
    level[2] = level[0] - 2;
    level[3] = 'U';
    level[4] = level[0] + 3;
    level[5] = 0;
    _log_with_level(level);
}

DWORD LogInfo(logger_ctx* ctx, const char* fmt, ...) {
    char level[5];
    level[0] = 'I';
    level[1] = level[0] + 5;
    level[2] = level[0] - 3;
    level[3] = level[1] + 1;
    level[4] = 0;
    _log_with_level(level);
}

DWORD LogWarn(logger_ctx* ctx, const char* fmt, ...) {
    char level[5];
    level[0] = 'W';
    level[1] = 'A';
    level[2] = 'R';
    level[3] = 'N';
    level[4] = 0;
    _log_with_level(level);
}

DWORD LogError(logger_ctx* ctx, const char* fmt, ...) {
    char level[6];
    level[0] = 'E';
    level[1] = level[2] = level[4] = 'R';
    level[3] = 'O';
    level[5] = 0;
    _log_with_level(level);
}

DWORD LogSuccess(logger_ctx* ctx, const char* fmt, ...) {
    char level[8];
    level[0] = level[5] = level[6] = 'S';
    level[1] = 'U';
    level[2] = level[3] = 'C';
    level[4] = 'E';
    level[7] = 0;
    _log_with_level(level);
}

} // namespace