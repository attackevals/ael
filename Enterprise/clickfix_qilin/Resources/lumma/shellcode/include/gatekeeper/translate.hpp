#pragma once
#include <type_traits>
#include <cstdint>
#include <cwchar>
#include <gatekeeper/phnt.h>

namespace gatekeeper {

// Translate WOW64 values to x64 syscall parameters
template <typename T>
[[nodiscard]] inline uint64_t translate(T&& val) noexcept {
    // Sign-extend pseudo-handles (-1, -2)
    if constexpr (std::is_same_v<std::decay_t<T>, HANDLE>) {
        return reinterpret_cast<int32_t>(val);
    }
    // Zero-extend pointers
    else if constexpr (std::is_pointer_v<std::decay_t<T>>) {
        return reinterpret_cast<uintptr_t>(val);
    }
    // Can't convert from nullptr_t to integer directly
    else if constexpr (std::is_same_v<std::decay_t<T>, std::nullptr_t>) {
        return 0ull;
    } 
    // Zero-extend pointer-sized syscall parameters
    else {
        return static_cast<uint64_t>(val);
    }
}

// Helper class to manage x64 kernel handles within WOW64
class HANDLE64 {
    uint64_t m_value = 0ull; // Reserve 8-byte slot in WOW64

public:
    HANDLE64() noexcept = default;

    // Returns a pointer to the inner 8-byte slot. This ensures the kernel
    // has room for the 8-byte write without clobbering the surroundings of a 
    // 4-byte handle
    [[nodiscard]] uint64_t* operator&() noexcept {
        return &m_value;
    }

    // Returns a 4-byte view for use with normal WOW64 API calls
    [[nodiscard]] operator HANDLE() const noexcept {
        return reinterpret_cast<HANDLE>(static_cast<uintptr_t>(m_value));
    }

    // Explicit conversion for the translation layer
    [[nodiscard]] explicit operator uint64_t() const noexcept {
        return m_value;
    }

    HANDLE64(const HANDLE64&) = delete;
    HANDLE64& operator=(const HANDLE64&) = delete;
};

struct alignas(8) UNICODE_STRING64 {
    uint16_t Length;
    uint16_t MaximumLength;
    uint32_t Pad = 0;
    uint64_t Buffer;

    UNICODE_STRING64(const wchar_t* str) noexcept 
        : Length(static_cast<uint16_t>(std::wcslen(str) * sizeof(wchar_t))),
          MaximumLength(static_cast<uint16_t>(Length + sizeof(wchar_t))),
          Buffer(translate(str)) {}
};
static_assert(sizeof(UNICODE_STRING64) == 16, "UNICODE_STRING64 size must be exactly 16 bytes");
static_assert(offsetof(UNICODE_STRING64, Buffer) == 8, "Buffer must reside at offset 8");

struct alignas(8) OBJECT_ATTRIBUTES64 {
    uint32_t Length = sizeof(OBJECT_ATTRIBUTES64);
    uint32_t Pad1 = 0;
    uint64_t RootDirectory = 0ull;
    uint64_t ObjectName;
    uint32_t Attributes = OBJ_CASE_INSENSITIVE;
    uint32_t Pad2 = 0;
    uint64_t SecurityDescriptor = 0ull;
    uint64_t SecurityQualityOfService = 0ull;

    OBJECT_ATTRIBUTES64(const UNICODE_STRING64* name) noexcept 
        : ObjectName(translate(name)) {}
};
static_assert(sizeof(OBJECT_ATTRIBUTES64) == 48, "OBJECT_ATTRIBUTES64 size must be exactly 48 bytes");
static_assert(offsetof(OBJECT_ATTRIBUTES64, ObjectName) == 16, "ObjectName must reside at offset 16");

struct alignas(8) LARGE_INTEGER64 {
    union {
        struct {
            uint32_t LowPart;
            int32_t  HighPart;
        };
        int64_t QuadPart;
    };

    LARGE_INTEGER64(int64_t val = 0) noexcept : QuadPart(val) {}
};
static_assert(sizeof(LARGE_INTEGER64) == 8, "LARGE_INTEGER64 size must be exactly 8 bytes");

struct alignas(8) FILE_POSITION_INFORMATION64 {
    LARGE_INTEGER64 CurrentByteOffset;
};
static_assert(sizeof(FILE_POSITION_INFORMATION64) == 8, "FILE_POSITION_INFORMATION64 size must be exactly 8 bytes");

struct alignas(8) FILE_END_OF_FILE_INFORMATION64 {
    LARGE_INTEGER64 EndOfFile;
};
static_assert(sizeof(FILE_END_OF_FILE_INFORMATION64) == 8, "FILE_END_OF_FILE_INFORMATION64 size must be exactly 8 bytes");

struct alignas(8) FILE_DIRECTORY_INFORMATION64 {
    uint32_t NextEntryOffset;
    uint32_t FileIndex;
    LARGE_INTEGER64 CreationTime;
    LARGE_INTEGER64 LastAccessTime;
    LARGE_INTEGER64 LastWriteTime;
    LARGE_INTEGER64 ChangeTime;
    LARGE_INTEGER64 EndOfFile;
    LARGE_INTEGER64 AllocationSize;
    uint32_t FileAttributes;
    uint32_t FileNameLength;
    WCHAR FileName[1];
};
static_assert(sizeof(FILE_DIRECTORY_INFORMATION64) == 72, "FILE_DIRECTORY_INFORMATION64 size must be exactly 72 bytes");
static_assert(offsetof(FILE_DIRECTORY_INFORMATION64, FileName) == 64, "FileName field must reside at offset 64");

struct alignas(8) IO_STATUS_BLOCK64 {
    union {
        uint32_t Status;
        uint64_t Pointer;
    };
    uint64_t Information;

    IO_STATUS_BLOCK64() noexcept : Pointer(0ull), Information(0ull) {}
};
static_assert(sizeof(IO_STATUS_BLOCK64) == 16, "IO_STATUS_BLOCK64 size must be exactly 16 bytes");
static_assert(offsetof(IO_STATUS_BLOCK64, Information) == 8, "Information field must reside at offset 8");

struct alignas(8) FILE_STANDARD_INFORMATION64 {
    LARGE_INTEGER64 AllocationSize; // 8 bytes (Offset 0)
    LARGE_INTEGER64 EndOfFile;      // 8 bytes (Offset 8)
    uint32_t        NumberOfLinks;  // 4 bytes (Offset 16)
    uint8_t         DeletePending;  // 1 byte  (Offset 20)
    uint8_t         Directory;      // 1 byte  (Offset 21)
    uint16_t        Pad;            // 2 bytes (Offset 22) - MANDATORY FOR WOW64 MATCH
};
static_assert(sizeof(FILE_STANDARD_INFORMATION64) == 24, "FILE_STANDARD_INFORMATION64 size must be exactly 24 bytes");
static_assert(offsetof(FILE_STANDARD_INFORMATION64, EndOfFile) == 8, "EndOfFile must reside at offset 8");
static_assert(offsetof(FILE_STANDARD_INFORMATION64, NumberOfLinks) == 16, "NumberOfLinks must reside at offset 16");

struct alignas(8) FILE_BASIC_INFORMATION64 {
    LARGE_INTEGER64 CreationTime;   // 8 bytes (Offset 0)
    LARGE_INTEGER64 LastAccessTime; // 8 bytes (Offset 8)
    LARGE_INTEGER64 LastWriteTime;  // 8 bytes (Offset 16)
    LARGE_INTEGER64 ChangeTime;     // 8 bytes (Offset 24)
    uint32_t        FileAttributes; // 4 bytes (Offset 32)
    uint32_t        Pad;            // 4 bytes (Offset 36) - MANDATORY FOR WOW64 MATCH
};
static_assert(sizeof(FILE_BASIC_INFORMATION64) == 40, "FILE_BASIC_INFORMATION64 size must be exactly 40 bytes");
static_assert(offsetof(FILE_BASIC_INFORMATION64, FileAttributes) == 32, "FileAttributes must reside at offset 8");
static_assert(offsetof(FILE_BASIC_INFORMATION64, LastAccessTime) == 8, "LastAccessTime must reside at offset 8");

} // namespace gatekeeper
