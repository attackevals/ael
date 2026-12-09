/*
 * This file defines various supporting utility functionality.
 */
#pragma once

#include "functions.hpp"
#include "xor_obfuscation.hpp"

#define _WIDENHELPER(x) L ## x
#define WIDEN(x) _WIDENHELPER(x)

#define ERROR_FAIL_GET_CURR_DIR 0x54103
#define ERROR_FAIL_ENUMERATE_DIR 0x54104
#define ERROR_FAIL_ALLOCATE_COPY_BUF 0x54105
#define ERROR_FAIL_ALLOCATE_DIR_ENUM_BUF 0x54106
#define ERROR_PATH_EXISTS_AS_FILE 0x54107

#define DIR_INFO_BUF_SIZE 8*1024
#define COPY_FILE_BUF_SIZE 16*1024

DWORD WriteFileBytes(func_pointers* fp, HANDLE h_file, char* buffer, DWORD buffer_len);

void pi_memcpy(void* dst, const void* src, size_t n);

void pi_memset(void* dst, unsigned char a, size_t n);

wchar_t pi_towlower(const wchar_t c);

bool strneq(const char* a, const char* b, size_t n);

void NarrowToWide(const char* src, wchar_t* dst, size_t n_char_dst);

void WideToNarrow(const wchar_t* src, char* dst, size_t n_char_dst);

void ConcatPathn(wchar_t* dst, const wchar_t* a, const wchar_t* b, size_t n_char_dst);

void ConcatWStrn(wchar_t* dst, const wchar_t* to_add, size_t n_char_dst);

void ConcatWStrn(wchar_t* dst, const wchar_t* a, const wchar_t* b, size_t n_char_dst);

void RemoveLastPathComponent(wchar_t* path);

const char* PointerToLeaf(const char* path);

const wchar_t* PointerToLeaf(const wchar_t* path);

void GetPrimaryDir(wchar_t* buf, const wchar_t* path, size_t n_char_buf);

bool IsDirectory(func_pointers* fp, const wchar_t* path, PDWORD error_code);

bool wstrieq(const wchar_t* a, const wchar_t* b);

const char* PointerToSubstr(const char* str, const char* substr);

bool IsSubstringi(const wchar_t* str, const wchar_t* substr);

bool StartsWith_ni(const wchar_t* str, const wchar_t* substr, size_t n);

bool EndsWith_i(const wchar_t* str, const wchar_t* substr);

bool FileNameMatchesSearchTerm(const wchar_t* name, const wchar_t* term);

DWORD CreateDirectories(func_pointers* fp, const wchar_t* path);

DWORD GetCurrNtDir(func_pointers* fp, wchar_t* buf, size_t n);

DWORD CopyFileNative(func_pointers* fp, const wchar_t* src, const wchar_t* dst, void* buf, size_t buf_size);