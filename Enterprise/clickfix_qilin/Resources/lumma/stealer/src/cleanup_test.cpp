/*
 * This file provides unit tests for deleting directories.
 */

#include "cleanup.hpp"
#include <cwchar>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
#include <gtest/gtest.h>

namespace gk = gatekeeper;
gk::ssn_table g_cleanup_test_ssn_table(gk::create_ssn_table_pic);

class CleanupTests : public ::testing::Test {
protected:
    HMODULE h_ntdll = LoadLibraryW(L"ntdll.dll");
    func_pointers mock_fp = {
        NULL,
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
        NULL,
        HeapAlloc,
        HeapCreate,
        HeapDestroy,
        HeapFree,
        NULL, // ZwWriteFile
        NULL,
        GetCursorPos,
        NULL, // ZwDelayExecution
        reinterpret_cast<RtlGetCurrentDirectory_U_t>(GetProcAddress(h_ntdll, "RtlGetCurrentDirectory_U")),
        ExpandEnvironmentStringsW,
        NULL, // ZwQueryDirectoryFile
        NULL, // ZwReadFile
        NULL, // ZwAllocateVirtualMemory
        NULL, // ZwFreeVirtualMemory
        NULL, // ZwDeleteFile
    };
    LPCWSTR base_test_dir = L"teststealercleanupmock";
    std::string large_data = "Lorem ipsum dolor sit amet, consectetur adipiscing elit";
    
    std::vector<std::string> files_to_make = {
        "test.json",
        "test.txt",
        "creds.yml",
        "a1.json",
        "passwords.txt",
        "passwords",
        "mypasswords",
        "test.mp3",
        "adminpasswords.json",
        "passwords4.txt",
        "creds.txt",
        "creds.json",
        "config.json",
        "sample.mock.db",
        "sample.mock2.db",
        "settings.yml",
        "passwords.docx",
        "azurecreds.json"
    };

    void create_test_file(std::filesystem::path file_path, const char* data) {
        std::ofstream fs_out;
        fs_out.open(file_path, std::ios::binary);
        ASSERT_TRUE(fs_out.is_open());
        fs_out.write(data, strlen(data));
        fs_out.close();
    }

    void resolve_functions() {
        if (!g_cleanup_test_ssn_table) {
            GTEST_SKIP() 
                << "[Gatekeeper] - Failed to populate SSN table: 0x" 
                << std::hex << g_cleanup_test_ssn_table.error();
        }

        gk::initalize_syscall_stub(gk::direct_syscall_pic);
        mock_fp.fp_ZwCreateFile = g_cleanup_test_ssn_table["ZwCreateFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwCreateFile)) 
            << "[Gatekeeper] - ZwCreateFile not found in SSN table";

        mock_fp.fp_ZwClose = g_cleanup_test_ssn_table["ZwClose"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwClose)) 
            << "[Gatekeeper] - ZwClose not found in SSN table";

        mock_fp.fp_ZwFlushBuffersFile = g_cleanup_test_ssn_table["ZwFlushBuffersFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwFlushBuffersFile)) 
            << "[Gatekeeper] - ZwFlushBuffersFile not found in SSN table";
        
        mock_fp.fp_ZwQueryInformationFile = g_cleanup_test_ssn_table["ZwQueryInformationFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwQueryInformationFile)) 
            << "[Gatekeeper] - ZwQueryInformationFile not found in SSN table";
        
        mock_fp.fp_ZwSetInformationFile = g_cleanup_test_ssn_table["ZwSetInformationFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwSetInformationFile)) 
            << "[Gatekeeper] - ZwSetInformationFile not found in SSN table";
        
        mock_fp.fp_ZwWriteFile = g_cleanup_test_ssn_table["ZwWriteFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwWriteFile)) 
            << "[Gatekeeper] - ZwWriteFile not found in SSN table";

        mock_fp.fp_ZwDelayExecution = g_cleanup_test_ssn_table["ZwDelayExecution"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwDelayExecution)) 
            << "[Gatekeeper] - ZwDelayExecution not found in SSN table";
        
        mock_fp.fp_ZwQueryDirectoryFile = g_cleanup_test_ssn_table["ZwQueryDirectoryFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwQueryDirectoryFile)) 
            << "[Gatekeeper] - ZwQueryDirectoryFile not found in SSN table";
        
        mock_fp.fp_ZwReadFile = g_cleanup_test_ssn_table["ZwReadFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwReadFile)) 
            << "[Gatekeeper] - ZwReadFile not found in SSN table";
        
        mock_fp.fp_ZwDeleteFile = g_cleanup_test_ssn_table["ZwDeleteFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwDeleteFile)) 
            << "[Gatekeeper] - ZwDeleteFile not found in SSN table";

        mock_fp.fp_ZwAllocateVirtualMemory = g_cleanup_test_ssn_table["ZwAllocateVirtualMemory"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwAllocateVirtualMemory)) 
            << "[Gatekeeper] - ZwAllocateVirtualMemory not found in SSN table";
        
        mock_fp.fp_ZwFreeVirtualMemory = g_cleanup_test_ssn_table["ZwFreeVirtualMemory"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwFreeVirtualMemory)) 
            << "[Gatekeeper] - ZwFreeVirtualMemory not found in SSN table";
    }

    virtual void SetUp() {
        BOOL wow;
        IsWow64Process(GetCurrentProcess(), &wow);
        if (!wow) {
            GTEST_SKIP() << "[Gatekeeper CleanupTest] - Tests must be run from WOW64 process";
        }

        resolve_functions();

        // Set up files and directories
        std::filesystem::remove_all(base_test_dir);
        std::vector<std::filesystem::path> directories = {
            L"teststealercleanupmock",
            L"teststealercleanupmock\\a1",
            L"teststealercleanupmock\\a1\\a2",
            L"teststealercleanupmock\\a1\\a2\\a3",
            L"teststealercleanupmock\\a1\\a2\\a3\\a4",
            L"teststealercleanupmock\\a1\\b2",
            L"teststealercleanupmock\\b1",
            L"teststealercleanupmock\\b1\\a2",
            L"teststealercleanupmock\\b1\\b2"
        };
        int i = 0;
        for (auto& dir : directories) {
            std::filesystem::create_directories(dir);
            for (auto& file_to_create: files_to_make) {
                auto path = dir / file_to_create;
                create_test_file(path, large_data.c_str());
            }
        }
    }

    virtual void TearDown() {
        std::filesystem::remove_all(base_test_dir);
    }
};

TEST_F(CleanupTests, TestDeleteDirectoryRecursive) {
    wchar_t buf[MAX_PATH+1];
    std::wstring nt_path = L"\\??\\" + std::filesystem::absolute(base_test_dir).wstring();
    std::wcscpy(buf, nt_path.c_str());
    ASSERT_TRUE(std::filesystem::exists(base_test_dir));
    ASSERT_EQ(ERROR_SUCCESS, DeleteDirectoryRecursive(&mock_fp, NULL, buf, MAX_PATH+1));
    ASSERT_FALSE(std::filesystem::exists(base_test_dir));
}