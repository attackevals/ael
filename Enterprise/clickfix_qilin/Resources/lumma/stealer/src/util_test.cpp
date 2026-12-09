/*
 * This file provides unit tests for various utility functions.
 */


#include "util.hpp"
#include <filesystem>
#include <fstream>
#include <vector>
#include <gtest/gtest.h>

namespace gk = gatekeeper;
gk::ssn_table g_util_test_ssn_table(gk::create_ssn_table_pic);

class UtilTestsFs : public ::testing::Test {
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
    };
    std::filesystem::path base_test_dir = std::filesystem::current_path() / "testutilmock";

    void resolve_functions() {
        if (!g_util_test_ssn_table) {
            GTEST_SKIP() 
                << "[Gatekeeper] - Failed to populate SSN table: 0x" 
                << std::hex << g_util_test_ssn_table.error();
        }
        gk::initalize_syscall_stub(gk::direct_syscall_pic);
        mock_fp.fp_ZwCreateFile = g_util_test_ssn_table["ZwCreateFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwCreateFile)) 
            << "[Gatekeeper] - ZwCreateFile not found in SSN table";
        
        mock_fp.fp_ZwClose = g_util_test_ssn_table["ZwClose"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwClose)) 
            << "[Gatekeeper] - ZwClose not found in SSN table";

        mock_fp.fp_ZwFlushBuffersFile = g_util_test_ssn_table["ZwFlushBuffersFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwFlushBuffersFile)) 
            << "[Gatekeeper] - ZwFlushBuffersFile not found in SSN table";
        
        mock_fp.fp_ZwQueryInformationFile = g_util_test_ssn_table["ZwQueryInformationFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwQueryInformationFile)) 
            << "[Gatekeeper] - ZwQueryInformationFile not found in SSN table";
        
        mock_fp.fp_ZwSetInformationFile = g_util_test_ssn_table["ZwSetInformationFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwSetInformationFile)) 
            << "[Gatekeeper] - ZwSetInformationFile not found in SSN table";
        
        mock_fp.fp_ZwWriteFile = g_util_test_ssn_table["ZwWriteFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwWriteFile)) 
            << "[Gatekeeper] - ZwWriteFile not found in SSN table";

        mock_fp.fp_ZwDelayExecution = g_util_test_ssn_table["ZwDelayExecution"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwDelayExecution)) 
            << "[Gatekeeper] - ZwDelayExecution not found in SSN table";

        mock_fp.fp_ZwQueryDirectoryFile = g_util_test_ssn_table["ZwQueryDirectoryFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwQueryDirectoryFile)) 
            << "[Gatekeeper] - ZwQueryDirectoryFile not found in SSN table";
        
        mock_fp.fp_ZwReadFile = g_util_test_ssn_table["ZwReadFile"];
        ASSERT_TRUE(static_cast<bool>(mock_fp.fp_ZwReadFile)) 
            << "[Gatekeeper] - ZwReadFile not found in SSN table";
    }

    virtual void SetUp() {
        std::filesystem::remove_all(base_test_dir);

        BOOL wow;
        IsWow64Process(GetCurrentProcess(), &wow);
        if (!wow) {
            GTEST_SKIP() << "[Gatekeeper UtilTest] - Tests must be run from WOW64 process";
        }

        resolve_functions();

        std::filesystem::create_directory(base_test_dir);
    }

    virtual void TearDown() {
        std::filesystem::remove_all(base_test_dir);
    }

    void CompareFiles(std::filesystem::path a, std::filesystem::path b) {
        std::ifstream f1(a, std::ios::binary | std::ios::ate), f2(b, std::ios::binary | std::ios::ate);
        ASSERT_FALSE(f1.fail());
        ASSERT_FALSE(f2.fail());
        ASSERT_EQ(f1.tellg(), f2.tellg());
        f1.seekg(0);
        f2.seekg(0);
        ASSERT_TRUE(std::equal(
            std::istreambuf_iterator<char>(f1),
            std::istreambuf_iterator<char>(),
            std::istreambuf_iterator<char>(f2)
        ));
    }
};

TEST(UtilTests, TestNarrowToWide) {
    wchar_t test[256];
    NarrowToWide("", test, 256);
    ASSERT_STREQ(test, L"");
    NarrowToWide("a", test, 256);
    ASSERT_STREQ(test, L"a");
    NarrowToWide("lorem ipsum 123", test, 256);
    ASSERT_STREQ(test, L"lorem ipsum 123");
    NarrowToWide("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/!@#$%^&*(){}[]\\", test, 256);
    ASSERT_STREQ(test, L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/!@#$%^&*(){}[]\\");
}

TEST(UtilTests, TestWideToNarrow) {
    char test[256];
    WideToNarrow(L"", test, 256);
    ASSERT_STREQ(test, "");
    WideToNarrow(L"a", test, 256);
    ASSERT_STREQ(test, "a");
    WideToNarrow(L"lorem ipsum 123", test, 256);
    ASSERT_STREQ(test, "lorem ipsum 123");
    WideToNarrow(L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/!@#$%^&*(){}[]\\", test, 256);
    ASSERT_STREQ(test, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/!@#$%^&*(){}[]\\");
}

TEST(UtilTests, TestTowlower) {
    wchar_t test[256];
    memset(test, 0, sizeof(test));
    LPCWSTR src = L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/!@#$%^&*(){}[]\\";
    for (int i = 0; i < wcslen(src); i++) {
        test[i] = pi_towlower(src[i]);
    }
    ASSERT_STREQ(test, L"abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyz0123456789+/!@#$%^&*(){}[]\\");
}

TEST(UtilTests, TestStrneq) {
    EXPECT_TRUE(strneq("", "", 0));
    EXPECT_TRUE(strneq("", "", 1));
    EXPECT_TRUE(strneq("", "", 5));
    EXPECT_TRUE(strneq(nullptr, nullptr, 0));
    EXPECT_TRUE(strneq(nullptr, nullptr, 500));
    EXPECT_TRUE(strneq("a", "a", 0));
    EXPECT_TRUE(strneq("a", "Z", 0));
    EXPECT_TRUE(strneq("a", "a", 1));
    EXPECT_TRUE(strneq("a", "a", 2));
    EXPECT_FALSE(strneq("a", "A", 1));
    EXPECT_FALSE(strneq(nullptr, "b", 1));
    EXPECT_FALSE(strneq("a", nullptr, 1));
    EXPECT_FALSE(strneq("a", "b", 1));
    EXPECT_FALSE(strneq("b", "a", 1));
    EXPECT_FALSE(strneq("", "a", 1));
    EXPECT_FALSE(strneq("b", "", 2));
    EXPECT_TRUE(strneq("teSting lorem IPSUM 1234 !@#$", "teSting lorem IPSUM 1234 !@#$", 29));
    EXPECT_FALSE(strneq("abcdefg", "abcdefh", 7));
    EXPECT_TRUE(strneq("abcdefg", "abcdefh", 6));
}

TEST(UtilTests, TestPointerToLeaf) {
    const char* test = "C:\\example\\path";
    EXPECT_STREQ(PointerToLeaf(test), "path");

    const char* test2 = "alreadyleaf";
    EXPECT_STREQ(PointerToLeaf(test2), "alreadyleaf");

    const wchar_t* wtest = L"C:\\example\\path";
    EXPECT_STREQ(PointerToLeaf(wtest), L"path");

    const wchar_t* wtest2 = L"alreadyleaf";
    EXPECT_STREQ(PointerToLeaf(wtest2), L"alreadyleaf");

    const wchar_t* wtest3 = L"\\??\\C:\\Users\\test.zip";
    EXPECT_STREQ(PointerToLeaf(wtest3), L"test.zip");
}

TEST(UtilTests, TestGetPrimaryDir) {
    const wchar_t* test = L"example\\path";
    wchar_t buf[100];
    GetPrimaryDir(buf, test, 100);
    EXPECT_STREQ(buf, L"example");

    const wchar_t* test2 = L"alreadyprimary";
    GetPrimaryDir(buf, test2, 100);
    EXPECT_STREQ(buf, L"alreadyprimary");

    const wchar_t* test3 = L"long\\path\\to\\test\\here";
    GetPrimaryDir(buf, test3, 100);
    EXPECT_STREQ(buf, L"long");
}

TEST_F(UtilTestsFs, TestCreateDirectories) {
    DWORD result;
    std::filesystem::path curr = std::filesystem::current_path();
    std::filesystem::path dir1 = curr / "testutilmock\\this\\does\\not\\exist\\a\\b\\c";
    std::wstring nt_dir1 = L"\\??\\" + dir1.wstring();
    EXPECT_FALSE(IsDirectory(&mock_fp, nt_dir1.c_str(), &result));
    EXPECT_EQ(result, ERROR_PATH_NOT_FOUND);
    
    std::filesystem::path base_dir = curr / "testutilmock";
    std::wstring nt_base_dir = L"\\??\\" + base_dir.wstring();
    EXPECT_EQ(ERROR_SUCCESS, CreateDirectories(&mock_fp, nt_base_dir.c_str()));
    EXPECT_TRUE(IsDirectory(&mock_fp, nt_base_dir.c_str(), &result));
    EXPECT_TRUE(std::filesystem::is_directory(L"testutilmock"));
    EXPECT_EQ(result, ERROR_SUCCESS);

    std::filesystem::path dir2 = curr / "testutilmock\\this";
    std::wstring nt_dir2 = L"\\??\\" + dir2.wstring();
    EXPECT_FALSE(IsDirectory(&mock_fp, nt_dir2.c_str(), &result));
    EXPECT_FALSE(std::filesystem::is_directory(L"testutilmock\\this"));
    EXPECT_EQ(result, ERROR_FILE_NOT_FOUND);
    
    EXPECT_EQ(ERROR_SUCCESS, CreateDirectories(&mock_fp, nt_base_dir.c_str()));
    EXPECT_TRUE(IsDirectory(&mock_fp, nt_base_dir.c_str(), &result));
    EXPECT_EQ(result, ERROR_SUCCESS);
    EXPECT_TRUE(std::filesystem::is_directory(L"testutilmock"));
    EXPECT_FALSE(IsDirectory(&mock_fp, nt_dir2.c_str(), &result));
    EXPECT_FALSE(std::filesystem::is_directory(L"testutilmock\\this"));
    EXPECT_EQ(result, ERROR_FILE_NOT_FOUND);
    
    std::filesystem::path dir3 = curr / "testutilmock\\this\\does\\not";
    std::wstring nt_dir3 = L"\\??\\" + dir3.wstring();
    EXPECT_EQ(ERROR_SUCCESS, CreateDirectories(&mock_fp, nt_dir3.c_str()));
    EXPECT_TRUE(IsDirectory(&mock_fp, nt_dir3.c_str(), &result));
    EXPECT_TRUE(std::filesystem::is_directory(L"testutilmock\\this\\does\\not"));
    EXPECT_EQ(result, ERROR_SUCCESS);

    std::filesystem::path dir4 = curr / "testutilmock\\this\\does\\not\\exist";
    std::wstring nt_dir4 = L"\\??\\" + dir4.wstring();
    EXPECT_FALSE(IsDirectory(&mock_fp, nt_dir4.c_str(), &result));
    EXPECT_FALSE(std::filesystem::is_directory(L"testutilmock\\this\\does\\not\\exist"));
    EXPECT_EQ(result, ERROR_FILE_NOT_FOUND);

    EXPECT_EQ(ERROR_SUCCESS, CreateDirectories(&mock_fp, nt_dir1.c_str()));
    EXPECT_TRUE(IsDirectory(&mock_fp, nt_dir1.c_str(), &result));
    EXPECT_TRUE(std::filesystem::is_directory(L"testutilmock\\this\\does\\not\\exist\\a\\b\\c"));
    EXPECT_EQ(result, ERROR_SUCCESS);
    EXPECT_EQ(ERROR_SUCCESS, CreateDirectories(&mock_fp, nt_dir1.c_str()));
}

TEST_F(UtilTestsFs, TestIsDirectory) {
    DWORD result;
    std::wstring base_dir_nt = L"\\??\\" + base_test_dir.wstring();
    EXPECT_TRUE(IsDirectory(&mock_fp, base_dir_nt.c_str(), &result));
    EXPECT_EQ(result, ERROR_SUCCESS);

    std::filesystem::path path_dne = base_test_dir / L"this" / L"pathdoesnotexist";
    std::wstring path_dne_nt = L"\\??\\" + path_dne.wstring();

    EXPECT_FALSE(IsDirectory(&mock_fp, path_dne_nt.c_str(), &result));
    EXPECT_EQ(result, ERROR_PATH_NOT_FOUND);

    std::filesystem::path not_a_dir = base_test_dir / L"notadir";
    std::wstring not_a_dir_nt = L"\\??\\" + not_a_dir.wstring();

    EXPECT_FALSE(IsDirectory(&mock_fp, not_a_dir_nt.c_str(), &result));
    EXPECT_EQ(result, ERROR_FILE_NOT_FOUND);

    std::ofstream dummy_file(not_a_dir.wstring(), std::ios::out | std::ios::trunc);
    dummy_file.close();
    ASSERT_TRUE(std::filesystem::exists(not_a_dir));
    
    EXPECT_FALSE(IsDirectory(&mock_fp, not_a_dir_nt.c_str(), &result));
    EXPECT_EQ(result, ERROR_PATH_EXISTS_AS_FILE);
}

TEST(UtilTests, TestWstrieq) {
    EXPECT_TRUE(wstrieq(L"", L""));
    EXPECT_TRUE(wstrieq(L"a", L"a"));
    EXPECT_TRUE(wstrieq(L"a", L"A"));
    EXPECT_TRUE(wstrieq(L"A", L"a"));
    EXPECT_FALSE(wstrieq(L"a", L"b"));
    EXPECT_FALSE(wstrieq(L"b", L"a"));
    EXPECT_FALSE(wstrieq(L"", L"a"));
    EXPECT_FALSE(wstrieq(L"b", L""));
    EXPECT_TRUE(wstrieq(L"teSting lorem IPSUM 1234 !@#$", L"testing LOREM ipsum 1234 !@#$"));
    EXPECT_FALSE(wstrieq(L"TESTING lorem ipsum 1234 !@#$", L"TESTING loem ipsum 1234 !@#$"));
    EXPECT_FALSE(wstrieq(L"TESTING lorem ipsum 1234 !@#$", L"TESTING lorem ipsum 1234 !@#"));
}

TEST(UtilTests, TestConcatWStrn) {
    wchar_t buf[256];
    buf[0] = L'\0';
    ConcatWStrn(buf, L"", 256);
    EXPECT_STREQ(buf, L"");

    ConcatWStrn(buf, L"!", 256);
    EXPECT_STREQ(buf, L"!");

    ConcatWStrn(buf, L"lorem IPSUM ", 256);
    EXPECT_STREQ(buf, L"!lorem IPSUM ");

    ConcatWStrn(buf, L"1234567890!@#", 256);
    EXPECT_STREQ(buf, L"!lorem IPSUM 1234567890!@#");

    ConcatWStrn(buf, L"testing", 30);
    EXPECT_STREQ(buf, L"!lorem IPSUM 1234567890!@#tes");

    ConcatWStrn(buf, L"testing", L" two strings", 30);
    EXPECT_STREQ(buf, L"testing two strings");
}

TEST(UtilTests, TestConcatPathn) {
    wchar_t buf[256];
    ConcatPathn(buf, L"C:\\test", L"abc", 256);
    EXPECT_STREQ(buf, L"C:\\test\\abc");

    ConcatPathn(buf, L"C:\\test", L"abc\\def", 256);
    EXPECT_STREQ(buf, L"C:\\test\\abc\\def");

    ConcatPathn(buf, L"a", L"1", 256);
    EXPECT_STREQ(buf, L"a\\1");
}

TEST(UtilTests, TestRemoveLastPathComponent) {
    wchar_t path[] = L"C:\\Users\\Public\\test";
    RemoveLastPathComponent(path);
    EXPECT_STREQ(path, L"C:\\Users\\Public");
    RemoveLastPathComponent(path);
    EXPECT_STREQ(path, L"C:\\Users");
    RemoveLastPathComponent(path);
    EXPECT_STREQ(path, L"C:\\");
    RemoveLastPathComponent(path);
    EXPECT_STREQ(path, L"C:\\");
}

TEST(UtilTests, TestPointerToSubstr) {
    const char* test = "hello world";
    EXPECT_STREQ(PointerToSubstr(test, "hello"), "hello world");
    EXPECT_STREQ(PointerToSubstr(test, "ello"), "ello world");
    EXPECT_STREQ(PointerToSubstr(test, "orld"), "orld");
    EXPECT_EQ(nullptr, PointerToSubstr(test, "HELLO"));
    EXPECT_EQ(nullptr, PointerToSubstr(test, "hello world!"));
    EXPECT_EQ(nullptr, PointerToSubstr(test, "aaa"));
}

TEST(UtilTests, TestIsSubstringi) {
    EXPECT_TRUE(IsSubstringi(L"", L""));
    EXPECT_TRUE(IsSubstringi(L"abc", L""));
    EXPECT_FALSE(IsSubstringi(L"", L"abc"));
    EXPECT_TRUE(IsSubstringi(L"abc", L"a"));
    EXPECT_TRUE(IsSubstringi(L"abc", L"Ab"));
    EXPECT_TRUE(IsSubstringi(L"AbC", L"aBc"));
    EXPECT_TRUE(IsSubstringi(L"aBc", L"bC"));
    EXPECT_TRUE(IsSubstringi(L"abc", L"c"));
    EXPECT_FALSE(IsSubstringi(L"a", L"abc"));
    EXPECT_FALSE(IsSubstringi(L"ab", L"abc"));
    EXPECT_FALSE(IsSubstringi(L"abc", L"ac"));
    EXPECT_TRUE(IsSubstringi(L"etetetetetetetetetetets", L"ETS"));
    EXPECT_TRUE(IsSubstringi(L"!!!!!!!!!!!!!!!!!!!!!0", L"!!0"));
    EXPECT_TRUE(IsSubstringi(L"lorem ipsum", L"SUM"));
    EXPECT_TRUE(IsSubstringi(L"lorem ipsum", L"LOREM IPSUM"));
    EXPECT_TRUE(IsSubstringi(L"lorem ipsum", L"lOrem"));
    EXPECT_TRUE(IsSubstringi(L"lorem ipsum", L"m IP"));
    EXPECT_FALSE(IsSubstringi(L"lorem ipsum", L"lorem ipsums"));
    EXPECT_FALSE(IsSubstringi(L"lorem ipsum", L"slorem ipsum"));
    EXPECT_FALSE(IsSubstringi(L"lorem ipsum", L"  "));
    EXPECT_FALSE(IsSubstringi(L"lorem ipsum", L"xz"));
}

TEST(UtilTests, TestStartsWith_ni) {
    EXPECT_TRUE(StartsWith_ni(L"", L"", 1));
    EXPECT_TRUE(StartsWith_ni(L"abc", L"", 1));
    EXPECT_FALSE(StartsWith_ni(L"", L"abc", 3));
    EXPECT_TRUE(StartsWith_ni(L"", L"abc", 0));
    EXPECT_TRUE(StartsWith_ni(L"abc", L"a", 1));
    EXPECT_TRUE(StartsWith_ni(L"abc", L"Ab", 2));
    EXPECT_TRUE(StartsWith_ni(L"AbC", L"aBc", 5));
    EXPECT_FALSE(StartsWith_ni(L"aBc", L"bC", 5));
    EXPECT_FALSE(StartsWith_ni(L"abc", L"c", 5));
    EXPECT_FALSE(StartsWith_ni(L"a", L"abc", 5));
    EXPECT_FALSE(StartsWith_ni(L"ab", L"abc", 5));
    EXPECT_FALSE(StartsWith_ni(L"abc", L"ac", 5));
    EXPECT_TRUE(StartsWith_ni(L"etetetetetetetetetetets", L"ET", 5));
    EXPECT_TRUE(StartsWith_ni(L"!!!!!!!!!!!!!!!!!!!!!0", L"!!!!!!!!!!!!!!!!!!!!!", 20));
    EXPECT_TRUE(StartsWith_ni(L"!!!!!!!!!!!!!!!!!!!!!0", L"!!!!!!!!!!!!!!!!!!!!!0", 20));
    EXPECT_TRUE(StartsWith_ni(L"lorem ipsum", L"LOREM IPSUM", 10));
    EXPECT_TRUE(StartsWith_ni(L"lorem ipsum", L"lOrem", 10));
    EXPECT_FALSE(StartsWith_ni(L"lorem ipsum", L"m IP", 10));
    EXPECT_FALSE(StartsWith_ni(L"lorem ipsum", L"lorem ipsums", 20));
    EXPECT_FALSE(StartsWith_ni(L"lorem ipsum", L"slorem ipsum", 20));
    EXPECT_FALSE(StartsWith_ni(L"lorem ipsum", L"  ", 20));
    EXPECT_FALSE(StartsWith_ni(L"lorem ipsum", L"xz", 20));
}

TEST(UtilTests, TestEndsWith_i) {
    EXPECT_TRUE(EndsWith_i(L"", L""));
    EXPECT_TRUE(EndsWith_i(L"abc", L""));
    EXPECT_FALSE(EndsWith_i(L"", L"abc"));
    EXPECT_TRUE(EndsWith_i(L"a", L"a"));
    EXPECT_TRUE(EndsWith_i(L"a", L"A"));
    EXPECT_TRUE(EndsWith_i(L"A", L"a"));
    EXPECT_FALSE(EndsWith_i(L"abc", L"Ab"));
    EXPECT_TRUE(EndsWith_i(L"AbC", L"aBc"));
    EXPECT_TRUE(EndsWith_i(L"aBc", L"bC"));
    EXPECT_TRUE(EndsWith_i(L"abc", L"c"));
    EXPECT_FALSE(EndsWith_i(L"a", L"abc"));
    EXPECT_FALSE(EndsWith_i(L"ab", L"abc"));
    EXPECT_FALSE(EndsWith_i(L"abc", L"ac"));
    EXPECT_TRUE(EndsWith_i(L"etetetetetetetetetetets", L"ETS"));
    EXPECT_TRUE(EndsWith_i(L"!!!!!!!!!!!!!!!!!!!!!0", L"!!0"));
    EXPECT_TRUE(EndsWith_i(L"lorem ipsum", L"SUM"));
    EXPECT_TRUE(EndsWith_i(L"lorem ipsum", L"LOREM IPSUM"));
    EXPECT_FALSE(EndsWith_i(L"lorem ipsum", L"lOrem"));
    EXPECT_FALSE(EndsWith_i(L"lorem ipsum", L"lorem ipsu"));
    EXPECT_FALSE(EndsWith_i(L"lorem ipsum", L"lorem ipsums"));
    EXPECT_FALSE(EndsWith_i(L"lorem ipsum", L"slorem ipsum"));
    EXPECT_FALSE(EndsWith_i(L"lorem ipsum", L"  "));
    EXPECT_FALSE(EndsWith_i(L"lorem ipsum", L"xz"));
}

// FileNameMatchesSearchTerm

TEST(UtilTests, TestFileNameMatchesSearchTerm) {
    // Catch-all
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"a", L"*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*"));

    // Asterisk at beginning
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"a", L"*a"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"*C"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"*Bc"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"*ABC"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"*!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"*!!!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*t"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.TXT", L"*xt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*txt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*.TXT"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*EST.txt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*TEST.txt"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"ABC", L"*a"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*AB"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*ac"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*abcd"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*nothing"));

    // Asterisk at beginning
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"a", L"*a"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"ABC", L"*c"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"*Bc"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"*AbC"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"*!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"*!!!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"*t"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*XT"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.TXT", L"*txt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"*.TXT"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"*EST.txt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"*test.txt"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*a"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*ab"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*ac"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*abcd"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"*nothing"));

    // Asterisk at end
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"a", L"a*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"ABC", L"a*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"Ab*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"aBC", L"abc*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"!*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"!!!*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"t*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"TE*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.TXT", L"test*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"test.*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"TEST.tx*"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"test.TXT*"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"c*"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"bc*"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"ac*"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"abcd*"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"nothing*"));

    // Asterisk in middle
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"ABC", L"a*c"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"a*Bc"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"aB*c"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"!!*!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"!*!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"t*t"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"te*XT"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.TXT", L"tes*txt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"test*.TXT"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"t*EST.txt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"test*txt"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"A.B.json", L"a.*.json"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"A..json", L"a.*.json"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"a*bcd"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"a*b"));;
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"no*thing"));

    // Filename
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"a.b", L"a.b"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"A.b", L"a.B"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.json", L"test.JSON"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.json", L"TEST.json"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"a.b", L"a.c"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"A.b", L"b.B"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"test.json", L"test2.JSON"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"test.json", L"test.a.JSON"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"test.json", L"TEST.txt"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"test.json", L"TEST.json."));

    // Pure substring
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"ABC", L"abc"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"aBc"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"aBc"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"Bc"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"aB"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"A"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"B"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"abc", L"C"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"!!!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"!!!", L"!!"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"test"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"tXT"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.TXT", L"es"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"test.txt", L"est"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"tx"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"TEST.txt", L"tes"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"A.B.json", L"json"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"A.B.json", L"b"));
    EXPECT_TRUE(FileNameMatchesSearchTerm(L"A..json", L"js"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"abcd"));
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"a b"));;
    EXPECT_FALSE(FileNameMatchesSearchTerm(L"abc", L"nothing"));
}

TEST_F(UtilTestsFs, TestGetCurrNtDir) {
    wchar_t buf[MAX_PATH + 5];
    ASSERT_EQ(GetCurrNtDir(&mock_fp, buf, MAX_PATH + 5), ERROR_SUCCESS);
    std::wstring want_path = L"\\??\\" + std::filesystem::current_path().wstring();
    ASSERT_STREQ(buf, want_path.c_str());
}

TEST_F(UtilTestsFs, TestCopyFileNative) {
    std::vector<unsigned char> buffer(COPY_FILE_BUF_SIZE);
    buffer.resize(COPY_FILE_BUF_SIZE);
    // Copy empty file
    std::filesystem::path empty_src = base_test_dir / "emptyfile.txt";
    std::filesystem::path empty_dst = base_test_dir / "emptydst.txt";
    std::wstring nt_empty_src = L"\\??\\" + empty_src.wstring();
    std::wstring nt_empty_dst = L"\\??\\" + empty_dst.wstring();
    std::ofstream h_empty_src(empty_src.wstring());
    ASSERT_TRUE(h_empty_src.is_open());
    h_empty_src.close();
    ASSERT_EQ(0, std::filesystem::file_size(empty_src));
    ASSERT_EQ(ERROR_SUCCESS, CopyFileNative(
        &mock_fp,
        nt_empty_src.c_str(),
        nt_empty_dst.c_str(),
        &(buffer[0]),
        COPY_FILE_BUF_SIZE
    ));
    ASSERT_TRUE(std::filesystem::exists(empty_dst));
    ASSERT_EQ(0, std::filesystem::file_size(empty_dst));

    // Copy small file
    std::string content = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum.";
    std::filesystem::path small_src = base_test_dir / "smallfile.txt";
    std::filesystem::path small_dst = base_test_dir / "smalldst.txt";
    std::wstring nt_small_src = L"\\??\\" + small_src.wstring();
    std::wstring nt_small_dst = L"\\??\\" + small_dst.wstring();
    std::ofstream h_small_src(small_src.wstring());
    ASSERT_TRUE(h_small_src.is_open());
    h_small_src << content;
    h_small_src.close();
    ASSERT_EQ(content.length(), std::filesystem::file_size(small_src));
    ASSERT_EQ(ERROR_SUCCESS, CopyFileNative(
        &mock_fp,
        nt_small_src.c_str(),
        nt_small_dst.c_str(),
        &(buffer[0]),
        COPY_FILE_BUF_SIZE
    ));
    ASSERT_TRUE(std::filesystem::exists(small_dst));
    ASSERT_EQ(std::filesystem::file_size(small_src), std::filesystem::file_size(small_dst));
    CompareFiles(small_src, small_dst);

    // Copy large file
    std::filesystem::path large_src = base_test_dir / "largefile.txt";
    std::filesystem::path large_dst = base_test_dir / "largedst.txt";
    std::wstring nt_large_src = L"\\??\\" + large_src.wstring();
    std::wstring nt_large_dst = L"\\??\\" + large_dst.wstring();
    std::ofstream h_large_src(large_src.wstring());
    ASSERT_TRUE(h_large_src.is_open());
    for (int i = 0; i < 32*1024; i++) {
        h_large_src << content;
    }
    h_large_src.close();
    size_t want_len = content.length()*32*1024;
    ASSERT_EQ(want_len, std::filesystem::file_size(large_src));
    ASSERT_EQ(ERROR_SUCCESS, CopyFileNative(
        &mock_fp,
        nt_large_src.c_str(),
        nt_large_dst.c_str(),
        &(buffer[0]),
        COPY_FILE_BUF_SIZE
    ));
    ASSERT_TRUE(std::filesystem::exists(large_dst));
    ASSERT_EQ(std::filesystem::file_size(large_src), std::filesystem::file_size(large_dst));
    CompareFiles(large_src, large_dst);
}
