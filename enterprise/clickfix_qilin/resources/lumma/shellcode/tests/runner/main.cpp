#include <windows.h>
#include "loadershellcode.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <vector>

std::vector<std::byte> read_file(const std::filesystem::path& path) {
    std::basic_ifstream<std::byte> file{ path, std::ios::binary };

    // ~basic_ifstream() closes the file handle
    return std::vector<std::byte>{
        std::istreambuf_iterator<std::byte>{file},
            std::istreambuf_iterator<std::byte>()
    };
}

int wmain(int argc, wchar_t* argv[]) {
    std::filesystem::path path;

    if (argc < 2) {
        path = std::filesystem::absolute(SHELLCODE_PATH);
    }
    else {
        path = std::filesystem::absolute(argv[1]);
    }

    auto bytes = read_file(path);

    void* rwx = VirtualAlloc(
        nullptr,
        bytes.size(),
        MEM_COMMIT | MEM_RESERVE,
        PAGE_EXECUTE_READWRITE
    );
    if (!rwx) {
        return EXIT_FAILURE;
    }

    std::copy_n(
        bytes.data(),
        bytes.size(),
        static_cast<std::byte*>(rwx)
    );

    std::vector<std::byte> payload = read_file(PAYLOAD_PATH);

    auto result = reinterpret_cast<loadershellcode_t>(rwx)(payload.data(), payload.size());
    VirtualFree(rwx, 0, MEM_RELEASE);
    if (ERROR_SUCCESS != result) {
        return result;
    }
    return EXIT_SUCCESS;
}