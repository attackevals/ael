// References:
//  - https://github.com/winsiderss/systeminformer phnt header files
//  - https://github.com/ivkin25/Process-Hollowing

#pragma once
#include <phnt.h>

#define IMAGE_FIRST_SECTION32(ntheader) \
  ((PIMAGE_SECTION_HEADER)(ULONG_PTR)((const BYTE *)&((const IMAGE_NT_HEADERS32 *)(ntheader))->OptionalHeader + \
                           ((const IMAGE_NT_HEADERS32 *)(ntheader))->FileHeader.SizeOfOptionalHeader))

typedef struct BASE_RELOCATION_BLOCK {
	DWORD VirtualAdress;
	DWORD SizeOfBlock;
} BASE_RELOCATION_BLOCK, *PBASE_RELOCATION_BLOCK;

typedef struct BASE_RELOCATION_ENTRY {
	USHORT Offset : 12;
	USHORT Type : 4;
} BASE_RELOCATION_ENTRY, *PBASE_RELOCATION_ENTRY;

using LoadLibraryW_t = decltype(&LoadLibraryW);
using GetProcAddress_t = decltype(&GetProcAddress);
using CreateProcessW_t = decltype(&CreateProcessW);
using GetLastError_t = decltype(&GetLastError);
using NtOpenSection_t = decltype(&NtOpenSection);
using NtCreateSection_t = decltype(&NtCreateSection);
using NtClose_t = decltype(&NtClose);
using NtMapViewOfSection_t = decltype(&NtMapViewOfSection);
using NtUnmapViewOfSection_t = decltype(&NtUnmapViewOfSection);
using NtResumeThread_t = decltype(&NtResumeThread);
using NtWriteVirtualMemory_t = decltype(&NtWriteVirtualMemory);
using NtQueryInformationProcess_t = decltype(&NtQueryInformationProcess);
using NtQueryInformationThread_t = decltype(&NtQueryInformationThread);
using NtReadVirtualMemory_t = decltype(&NtReadVirtualMemory);
using NtAllocateVirtualMemory_t = decltype(&NtAllocateVirtualMemory);
using NtSetInformationThread_t = decltype(&NtSetInformationThread);
using NtFreeVirtualMemory_t = decltype(&NtFreeVirtualMemory);
using RtlDecompressFragment_t = NTSTATUS(NTAPI*)(USHORT CompressionFormat, PUCHAR UncompressedFragment, ULONG UncompressedFragmentSize, PUCHAR CompressedBuffer, ULONG CompressedBufferSize, ULONG FragmentOffset, PULONG FinalUncompressedSize, PVOID WorkSpace);
using RtlGetCompressionWorkSpaceSize_t = NTSTATUS(NTAPI*)(USHORT CompressionFormatAndEngine, PULONG CompressBufferWorkSpaceSize, PULONG CompressFragmentWorkSpaceSize);
using NtProtectVirtualMemory_t = decltype(&NtProtectVirtualMemory);

typedef ULONG (__stdcall *RtlNtStatusToDosError_t)(
    NTSTATUS Status
);

// Bundle function pointers into one convenient struct
struct func_pointers {
    HMODULE h_ntdll;
    HANDLE h_ntdll_section;
    HMODULE h_kernel32;
    HANDLE h_kernel32_section;
    LoadLibraryW_t fp_LoadLibraryW;
    GetProcAddress_t fp_GetProcAddress;
    CreateProcessW_t fp_CreateProcessW;
    GetLastError_t fp_GetLastError;
    NtCreateSection_t fp_NtCreateSection;
    NtOpenSection_t fp_NtOpenSection;
    NtClose_t fp_NtClose;
    NtMapViewOfSection_t fp_NtMapViewOfSection;
    NtUnmapViewOfSection_t fp_NtUnmapViewOfSection;
    NtResumeThread_t fp_NtResumeThread;
    NtWriteVirtualMemory_t fp_NtWriteVirtualMemory;
    NtQueryInformationProcess_t fp_NtQueryInformationProcess;
    NtQueryInformationThread_t fp_NtQueryInformationThread;
    NtReadVirtualMemory_t fp_NtReadVirtualMemory;
    NtAllocateVirtualMemory_t fp_NtAllocateVirtualMemory;
    NtSetInformationThread_t fp_NtSetInformationThread;
    NtFreeVirtualMemory_t fp_NtFreeVirtualMemory;
    RtlDecompressFragment_t fp_RtlDecompressFragment;
    RtlGetCompressionWorkSpaceSize_t fp_RtlGetCompressionWorkSpaceSize;
    NtProtectVirtualMemory_t fp_NtProtectVirtualMemory;
    RtlNtStatusToDosError_t fp_RtlNtStatusToDosError;
};

struct hollow_context {
    struct func_pointers fp;
    PROCESS_INFORMATION target_process_info;
    WOW64_CONTEXT target_thread_ctx;
    PEB32 target_peb;
};