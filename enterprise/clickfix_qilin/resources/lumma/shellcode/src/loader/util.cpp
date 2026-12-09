#include "util.hpp"

// Position-independent implementation of memcpy
void pi_memcpy(void* dst, const void* src, size_t n) {
    char* c_src = (char*)src;
    char* c_dst = (char*)dst;
    for (size_t i = 0; i < n; i++) {
        c_dst[i] = c_src[i];
    }
}

// Position-independent implementation of memset
void pi_memset(void* dst, unsigned char a, size_t n) {
    unsigned char* c_dst = (unsigned char*)dst;
    for (size_t i = 0; i < n; i++) {
        c_dst[i] = a;
    }
}

// Position-independent implementation of string equality
bool pi_strneq(const char* a, const char* b, size_t n) {
    if (a == nullptr) {
        return b == nullptr;
    } else if (b == nullptr) {
        return a == nullptr;
    }
    for (size_t i = 0; i < n; i++) {
        if (a[i] == '\0') {
            return b[i] == '\0';
        } else if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}