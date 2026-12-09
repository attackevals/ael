#include <gatekeeper/gatekeeper.hpp>
#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>

namespace gk = gatekeeper;

gk::ssn_table g_test_ssn_table(gk::create_ssn_table_pic);

class GatekeeperTests : public ::testing::Test {
protected:
    std::wstring test_path;
    std::string test_data = "aslさld";

    void SetUp() override {
        std::filesystem::path current_dir = std::filesystem::current_path();
        std::filesystem::path file_path = current_dir / "test.bin";

        test_path = L"\\??\\" + file_path.wstring();

        std::ofstream test_file(file_path, std::ios::binary | std::ios::trunc);
        ASSERT_TRUE(test_file.is_open()) << "Failed to initialize local test file.";
        test_file.write(test_data.c_str(), test_data.size());
        test_file.close();
    }

    void TearDown() override {
        std::filesystem::path file_path = std::filesystem::current_path() / "test.bin";
        std::filesystem::remove(file_path);
    }

public:
    static void SetUpTestSuite() {
        BOOL wow;
        IsWow64Process(GetCurrentProcess(), &wow);
        if (!wow) {
            GTEST_SKIP() << "[Gatekeeper] - Tests must be run from WOW64 process";
        }

        if (!g_test_ssn_table) {
            GTEST_SKIP() 
                << "[Gatekeeper] - Failed to populate SSN table: 0x" 
                << std::hex << g_test_ssn_table.error();
        }

        gk::initalize_syscall_stub(gk::direct_syscall_pic);
    }
};

TEST_F(GatekeeperTests, ZwOpenFile) {
    gk::syscall ZwOpenFile_ = g_test_ssn_table["ZwOpenFile"];
    ASSERT_TRUE(static_cast<bool>(ZwOpenFile_)) 
        << "[Gatekeeper] - ZwOpenFile not found in SSN table";

    gk::syscall ZwClose_ = g_test_ssn_table["ZwClose"];
    ASSERT_TRUE(static_cast<bool>(ZwClose_)) 
        << "[Gatekeeper] - ZwClose not found in SSN table";

    gk::UNICODE_STRING64 path(test_path.c_str());
    gk::OBJECT_ATTRIBUTES64 attrs(&path);
    gk::HANDLE64 file;
    gk::IO_STATUS_BLOCK64 io_status;
    NTSTATUS status = ZwOpenFile_(
        &file,
        GENERIC_READ | SYNCHRONIZE,
        &attrs,
        &io_status,
        FILE_SHARE_READ,
        FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwOpenFile failed with NTSTATUS: 0x" 
        << std::hex << status;

    status = ZwClose_(file);
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwClose failed with NTSTATUS: 0x" 
        << std::hex << status;
}

TEST_F(GatekeeperTests, ZwCreateFile) {
    gk::syscall ZwCreateFile_ = g_test_ssn_table["ZwCreateFile"];
    ASSERT_TRUE(static_cast<bool>(ZwCreateFile_)) 
        << "[Gatekeeper] - ZwCreateFile not found in SSN table";

    gk::syscall ZwClose_ = g_test_ssn_table["ZwClose"];
    ASSERT_TRUE(static_cast<bool>(ZwClose_)) 
        << "[Gatekeeper] - ZwClose not found in SSN table";

    gk::UNICODE_STRING64 path(test_path.c_str());
    gk::OBJECT_ATTRIBUTES64 attrs(&path);
    gk::HANDLE64 file;
    gk::IO_STATUS_BLOCK64 io_status;
    NTSTATUS status = ZwCreateFile_(
        &file,
        GENERIC_READ | SYNCHRONIZE,
        &attrs,
        &io_status,
        nullptr,
        FILE_ATTRIBUTE_NORMAL,
        FILE_SHARE_READ,
        FILE_OPEN,
        FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT,
        nullptr,
        0
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwCreateFile failed with NTSTATUS: 0x" 
        << std::hex << status;

    status = ZwClose_(file);
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwClose failed with NTSTATUS: 0x" 
        << std::hex << status;
}

TEST_F(GatekeeperTests, ZwQueryInformationFile) {
    gk::syscall ZwOpenFile_ = g_test_ssn_table["ZwOpenFile"];
    ASSERT_TRUE(static_cast<bool>(ZwOpenFile_)) 
        << "[Gatekeeper] - ZwOpenFile not found in SSN table";

    gk::syscall ZwQueryInformationFile_ = g_test_ssn_table["ZwQueryInformationFile"];
    ASSERT_TRUE(static_cast<bool>(ZwQueryInformationFile_)) 
        << "[Gatekeeper] - ZwQueryInformationFile not found in SSN table";

    gk::syscall ZwClose_ = g_test_ssn_table["ZwClose"];
    ASSERT_TRUE(static_cast<bool>(ZwClose_)) 
        << "[Gatekeeper] - ZwClose not found in SSN table";

    gk::UNICODE_STRING64 path(test_path.c_str());
    gk::OBJECT_ATTRIBUTES64 attrs(&path);
    gk::HANDLE64 file;
    gk::IO_STATUS_BLOCK64 io_status;
    NTSTATUS status = ZwOpenFile_(
        &file,
        GENERIC_READ | SYNCHRONIZE,
        &attrs,
        &io_status,
        FILE_SHARE_READ,
        FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwOpenFile failed with NTSTATUS: 0x" 
        << std::hex << status;

    gk::FILE_STANDARD_INFORMATION64 file_info = { 0 };
    gk::IO_STATUS_BLOCK64 query_io_status;
    status = ZwQueryInformationFile_(
        file,
        &query_io_status,
        &file_info,
        sizeof(gk::FILE_STANDARD_INFORMATION64),
        FileStandardInformation
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwQueryInformationFile failed with NTSTATUS: 0x" 
        << std::hex << status;
    EXPECT_EQ(file_info.EndOfFile.QuadPart, static_cast<int64_t>(test_data.size()));

    status = ZwClose_(file);
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwClose failed with NTSTATUS: 0x" 
        << std::hex << status;
}

TEST_F(GatekeeperTests, ZwReadFile) {
    gk::syscall ZwOpenFile_ = g_test_ssn_table["ZwOpenFile"];
    ASSERT_TRUE(static_cast<bool>(ZwOpenFile_)) 
        << "[Gatekeeper] - ZwOpenFile not found in SSN table";

    gk::syscall ZwReadFile_ = g_test_ssn_table["ZwReadFile"];
    ASSERT_TRUE(static_cast<bool>(ZwReadFile_)) 
        << "[Gatekeeper] - ZwReadFile not found in SSN table";

    gk::syscall ZwClose_ = g_test_ssn_table["ZwClose"];
    ASSERT_TRUE(static_cast<bool>(ZwClose_)) 
        << "[Gatekeeper] - ZwClose not found in SSN table";

    gk::UNICODE_STRING64 path(test_path.c_str());
    gk::OBJECT_ATTRIBUTES64 attrs(&path);
    gk::HANDLE64 file;
    gk::IO_STATUS_BLOCK64 io_status;
    NTSTATUS status = ZwOpenFile_(
        &file,
        GENERIC_READ | SYNCHRONIZE,
        &attrs,
        &io_status,
        FILE_SHARE_READ,
        FILE_NON_DIRECTORY_FILE | FILE_SYNCHRONOUS_IO_NONALERT
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwOpenFile failed with NTSTATUS: 0x" 
        << std::hex << status;

    char read_buffer[64] = { 0 };
    gk::IO_STATUS_BLOCK64 read_io_status;
    status = ZwReadFile_(
        file,
        nullptr,
        nullptr,
        nullptr,
        &read_io_status,
        read_buffer,
        sizeof(read_buffer),
        nullptr,
        nullptr
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwReadFile failed with NTSTATUS: 0x" 
        << std::hex << status;

    std::string read_result(read_buffer);
    EXPECT_EQ(read_result, test_data);

    status = ZwClose_(file);
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwClose failed with NTSTATUS: 0x" 
        << std::hex << status;
}

TEST_F(GatekeeperTests, ZwDelayExecution) {
    gk::syscall ZwDelayExecution_ = g_test_ssn_table["ZwDelayExecution"];
    ASSERT_TRUE(static_cast<bool>(ZwDelayExecution_)) 
        << "[Gatekeeper] - ZwDelayExecution not found in SSN table";

    gk::LARGE_INTEGER64 interval(-500000LL);
    NTSTATUS status = ZwDelayExecution_(
        FALSE,
        &interval
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwDelayExecution failed with NTSTATUS: 0x" 
        << std::hex << status;
}

TEST_F(GatekeeperTests, ZwAllocateVirtualMemory) {
    gk::syscall ZwAllocateVirtualMemory_ = g_test_ssn_table["ZwAllocateVirtualMemory"];
    ASSERT_TRUE(static_cast<bool>(ZwAllocateVirtualMemory_))
        << "[Gatekeeper] - ZwAllocateVirtualMemory not found in SSN table";

    gk::syscall ZwFreeVirtualMemory_ = g_test_ssn_table["ZwFreeVirtualMemory"];
    ASSERT_TRUE(static_cast<bool>(ZwFreeVirtualMemory_))
        << "[Gatekeeper] - ZwFreeVirtualMemory_ not found in SSN table";

    uint64_t buf = 0ull;
    uint64_t size = 1;
    NTSTATUS status = ZwAllocateVirtualMemory_(
        NtCurrentProcess(),
        &buf,
        0,
        &size,
        MEM_RESERVE | MEM_COMMIT,
        PAGE_READWRITE
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwAllocateVirtualMemory failed with NTSTATUS: 0x" 
        << std::hex << status;

    status = ZwFreeVirtualMemory_(
        NtCurrentProcess(),
        &buf,
        &size,
        MEM_RELEASE
    );
    ASSERT_TRUE(NT_SUCCESS(status)) 
        << "[Gatekeeper] - ZwFreeVirtualMemory failed with NTSTATUS: 0x" 
        << std::hex << status;
}
