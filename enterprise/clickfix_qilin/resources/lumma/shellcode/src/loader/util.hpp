#pragma once

void pi_memcpy(void* dst, const void* src, size_t n);

void pi_memset(void* dst, unsigned char a, size_t n);

bool pi_strneq(const char* a, const char* b, size_t n);