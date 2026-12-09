/*
 * This file provides unit tests for encrypted logger functionality
 */

#include "logger.hpp"
#include "util.hpp"
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>

namespace gk = gatekeeper;
gk::ssn_table g_logger_test_ssn_table(gk::create_ssn_table_pic);

// Sets mock system time value: 2025-01-02T13:14:15.678 (Thursday)
void WINAPI mock_GetSystemTime(LPSYSTEMTIME lpSystemTime) {
    lpSystemTime->wYear = 2025;
    lpSystemTime->wMonth = 1;
    lpSystemTime->wDayOfWeek = 4;
    lpSystemTime->wDay = 2;
    lpSystemTime->wHour = 13;
    lpSystemTime->wMinute = 14;
    lpSystemTime->wSecond = 15;
    lpSystemTime->wMilliseconds = 678;
}

// Fills buffer with 0x2
NTSTATUS WINAPI mock_BCryptGenRandom(
    BCRYPT_ALG_HANDLE hAlgorithm,
    PUCHAR            pbBuffer,
    ULONG             cbBuffer,
    ULONG             dwFlags
) {
    for (ULONG i = 0; i < cbBuffer; i++) {
        pbBuffer[i] = 0x2;
    }
    return STATUS_SUCCESS;
}

class LoggerTest : public ::testing::Test {
protected:
    std::filesystem::path test_log_path = std::filesystem::current_path() / "limu_test_log_file.log";
    std::wstring test_log_path_str = test_log_path.wstring();
    std::wstring test_log_nt_path = L"\\??\\" + test_log_path_str;
    logger_ctx mock_ctx;
    HMODULE h_ntdll = LoadLibraryW(L"ntdll.dll");
    func_pointers mock_logger_fp = {
        h_ntdll,
        NULL,
        NULL,
        NULL,
        NULL,
        LoadLibraryW,
        GetLastError,
        NULL, // ZwCreateFile
        NULL, // ZwClose
        NULL, // ZwFlushBuffersFile
        NULL, // ZwQueryInformationFile
        NULL, // ZwSetInformationFile
        reinterpret_cast<RtlNtStatusToDosError_t>(GetProcAddress(h_ntdll, "RtlNtStatusToDosError")),
        _vsnprintf,
        _snprintf,
        mock_GetSystemTime,
        HeapAlloc,
        HeapCreate,
        HeapDestroy,
        HeapFree,
        NULL, // ZwWriteFile
        mock_BCryptGenRandom
    };

    std::string GetLogFileContents() {
        std::ifstream log_file(test_log_path);
        std::stringstream buf;
        buf << log_file.rdbuf();
        return buf.str();
    }

    void resolve_functions() {
        if (!g_logger_test_ssn_table) {
            GTEST_SKIP() 
                << "[Gatekeeper] - Failed to populate SSN table: 0x" 
                << std::hex << g_logger_test_ssn_table.error();
        }

        gk::initalize_syscall_stub(gk::direct_syscall_pic);
        mock_logger_fp.fp_ZwCreateFile = g_logger_test_ssn_table["ZwCreateFile"];
        ASSERT_TRUE(static_cast<bool>(mock_logger_fp.fp_ZwCreateFile)) 
            << "[Gatekeeper] - ZwCreateFile not found in SSN table";
        
        mock_logger_fp.fp_ZwClose = g_logger_test_ssn_table["ZwClose"];
        ASSERT_TRUE(static_cast<bool>(mock_logger_fp.fp_ZwClose)) 
            << "[Gatekeeper] - ZwClose not found in SSN table";

        mock_logger_fp.fp_ZwFlushBuffersFile = g_logger_test_ssn_table["ZwFlushBuffersFile"];
        ASSERT_TRUE(static_cast<bool>(mock_logger_fp.fp_ZwFlushBuffersFile)) 
            << "[Gatekeeper] - ZwFlushBuffersFile not found in SSN table";
        
        mock_logger_fp.fp_ZwQueryInformationFile = g_logger_test_ssn_table["ZwQueryInformationFile"];
        ASSERT_TRUE(static_cast<bool>(mock_logger_fp.fp_ZwQueryInformationFile)) 
            << "[Gatekeeper] - ZwQueryInformationFile not found in SSN table";
        
        mock_logger_fp.fp_ZwSetInformationFile = g_logger_test_ssn_table["ZwSetInformationFile"];
        ASSERT_TRUE(static_cast<bool>(mock_logger_fp.fp_ZwSetInformationFile)) 
            << "[Gatekeeper] - ZwSetInformationFile not found in SSN table";
        
        mock_logger_fp.fp_ZwWriteFile = g_logger_test_ssn_table["ZwWriteFile"];
        ASSERT_TRUE(static_cast<bool>(mock_logger_fp.fp_ZwWriteFile)) 
            << "[Gatekeeper] - ZwWriteFile not found in SSN table";
    }

    virtual void SetUp() {
        // Clear test log file if it exists
        if (std::filesystem::exists(test_log_path)) {
            ASSERT_TRUE(std::filesystem::remove(test_log_path));
        }

        BOOL wow;
        IsWow64Process(GetCurrentProcess(), &wow);
        if (!wow) {
            GTEST_SKIP() << "[Gatekeeper LoggerTest] - Tests must be run from WOW64 process";
        }

        resolve_functions();
    }

    virtual void TearDown() {
        AesLogger::CloseLogger(&mock_ctx);
        ASSERT_TRUE(std::filesystem::remove(test_log_path));
    }
};

TEST_F(LoggerTest, TestLogMessagesEncSingle) {
    ASSERT_EQ(AesLogger::InitializeLogger(&mock_logger_fp, test_log_nt_path.c_str(), TRUE, &mock_ctx), ERROR_SUCCESS);
    
    // Verify encrypted logger key was copied correctly
    unsigned char want_encrypted_key[] = {
        0x48,0xa6,0x0a,0xa9,0xcd,0x93,0x8b,0x2e,
        0x97,0x56,0x92,0x49,0xb3,0xa0,0x7c,0xcc,
        0xc6,0x0b,0x99,0xf6,0x19,0xa3,0xdb,0xbb,
        0x14,0x4e,0x2b,0xf5,0x87,0x1c,0x47,0x7c
    };
    ASSERT_EQ(memcmp(mock_ctx.encryption_key, want_encrypted_key, PI_AES_KEYLEN), 0);

    // Verify log messages
    ASSERT_EQ(AesLogger::LogDebug(&mock_ctx, "Test message: %d %s", 1, "hi"), ERROR_SUCCESS);
    
    // Verify correct IV placement
    unsigned char want_iv[PI_AES_BLOCKLEN] = {
        0x2,0x2,0x2,0x2,0x2,0x2,0x2,0x2,
        0x2,0x2,0x2,0x2,0x2,0x2,0x2,0x2
    };
    EXPECT_EQ(memcmp(mock_ctx.formatting_buf, want_iv, PI_AES_BLOCKLEN), 0);
    
    // Verify correct formatting and encryption
    LPCSTR want_partial = "Test message: 1 hi";
    EXPECT_STREQ(mock_ctx.formatting_buf + LOG_MSG_MAX_LEN + 1 + PI_AES_BLOCKLEN, want_partial);
    LPCSTR want_plaintext = "[DEBUG] [2025-01-02T13:14:15.678] Test message: 1 hi";
    PI_AesCtrCrypt(mock_ctx.encryption_key, want_iv, (unsigned char*)(mock_ctx.formatting_buf) + PI_AES_BLOCKLEN, strlen(want_plaintext));
    EXPECT_STREQ(mock_ctx.formatting_buf + PI_AES_BLOCKLEN, want_plaintext);

    // Verify written to file
    LPCSTR want_encoded = "AgICAgICAgICAgICAgICAlnz/DNksYSlTkhoe7Xg+NjBBa4CF0voE6n95SdcI6B9IhxGUQaark+iS3zgmn8ItciFzdk=\n";
    EXPECT_STREQ(GetLogFileContents().c_str(), want_encoded);
}

TEST_F(LoggerTest, TestLogMessagesEncMultiple) {
    ASSERT_EQ(AesLogger::InitializeLogger(&mock_logger_fp, test_log_nt_path.c_str(), TRUE, &mock_ctx), ERROR_SUCCESS);

    ASSERT_EQ(AesLogger::LogDebug(&mock_ctx, "Test debug."), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogInfo(&mock_ctx, "Test info: %s", "msg"), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogWarn(&mock_ctx, "Test warning: %d %d", 1, 2), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogError(&mock_ctx, "Test ERROR"), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogSuccess(&mock_ctx, "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."), ERROR_SUCCESS);

    LPCSTR want_contents = R"(AgICAgICAgICAgICAgICAlnz/DNksYSlTkhoe7Xg+NjBBa4CF0voE6n95SdcI6B9IhxGUQaarkaiWnrm0w==
AgICAgICAgICAgICAgICAln+9zd+q/neJ0pqfK39+cTcB8hnFULjFqf24TxEIq8YX2h3RwHO50yhVzWhkGlV
AgICAgICAgICAgICAgICAlng+CN/q/neJ0pqfK39+cTcB8hnFULjFqf24TxEIq8YX2h3RwHO+UO1VmbvmiASpNmX
AgICAgICAgICAgICAgICAlny6yN+pISlTkhoe7Xg+NjBBa4CF0voE6n95SdcI6B9IhxGUQaarmeVakDT
AgICAgICAgICAgICAgICAlnk7DJys4rWSFoDe7D//cTcBLFmFCzjEaf24ChDILlzSARPFDmB/EeqGGbxjm9ftZ3Kyd+qnk/Hbx4rqwNlYLOHaQyp3tATg1ZlrotnuezTaHdPtlbaB1O2P5MbZukdTUfNehSY0uObj1U/+PNH8HlWI8mc4tZkEplT9a8zowFkoBuDzXYO/AQ2EfZE8pYR+pZxJtyfIfArggJOR2b36M9lKBYky6OzfyIXf28hPcdCSvAJ/+trDSJJlHg4jw0Ye0ZvJynGSpNeNbota87nJ/tvenKv0upxwWAS3MxZ6hdXzt37hrge0HtKZyTm9JzeYYJ6sSy0zBRYFXyjqD8zrrXEr3ltXuX1zSll9Pdq7l5j9IRYtpdeJdKmw3mbbjPKFCRQtMUS5AjMIK3q7IGCYrKhKy4SQ/YXIS8kBriQWMan1Zx9ReVLAnTrTV3GdinMIBDdjN1dA62j/Lr+yv5oUUA5WMzEapC+UH5uB7M2iljX1SWJSqL7Jn404NqIxF4ptc+Q79Lnl5douc61JX4JRIOmFQm1AKAYLDlvMr46ieyT/vOrbxPFGFXD+r+75TZnGO9I+tVa7zsDkORoS3XtbgBLThgN9kEQX/R1C/dQiPIteqRbrQt1R5kWNDSZmMcP6uU=
)";
    EXPECT_STREQ(GetLogFileContents().c_str(), want_contents);
}


TEST_F(LoggerTest, TestLogMessagesPlaintextSingle) {
    ASSERT_EQ(AesLogger::InitializeLogger(&mock_logger_fp, test_log_nt_path.c_str(), FALSE, &mock_ctx), ERROR_SUCCESS);

    // Verify log messages
    ASSERT_EQ(AesLogger::LogDebug(&mock_ctx, "Test message: %d %s", 1, "hi"), ERROR_SUCCESS);

    // Verify correct formatting
    LPCSTR want_plaintext = "[DEBUG] [2025-01-02T13:14:15.678] Test message: 1 hi\n";
    EXPECT_STREQ(mock_ctx.formatting_buf + PI_AES_BLOCKLEN, want_plaintext);

    // Verify written to file
    EXPECT_STREQ(GetLogFileContents().c_str(), want_plaintext);
}

TEST_F(LoggerTest, TestLogMessagesPlaintextMultiple) {
    ASSERT_EQ(AesLogger::InitializeLogger(&mock_logger_fp, test_log_nt_path.c_str(), FALSE, &mock_ctx), ERROR_SUCCESS);

    ASSERT_EQ(AesLogger::LogDebug(&mock_ctx, "Test debug."), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogInfo(&mock_ctx, "Test info: %s", "msg"), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogWarn(&mock_ctx, "Test warning: %d %d", 1, 2), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogError(&mock_ctx, "Test ERROR"), ERROR_SUCCESS);
    ASSERT_EQ(AesLogger::LogSuccess(&mock_ctx, "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."), ERROR_SUCCESS);

    LPCSTR want_contents = R"([DEBUG] [2025-01-02T13:14:15.678] Test debug.
[INFO] [2025-01-02T13:14:15.678] Test info: msg
[WARN] [2025-01-02T13:14:15.678] Test warning: 1 2
[ERROR] [2025-01-02T13:14:15.678] Test ERROR
[SUCCESS] [2025-01-02T13:14:15.678] Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.
)";

    EXPECT_STREQ(GetLogFileContents().c_str(), want_contents);
}