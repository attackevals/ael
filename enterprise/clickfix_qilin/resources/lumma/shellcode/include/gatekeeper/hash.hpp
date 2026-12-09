#pragma once
#include <gatekeeper/seed.hpp>
#include <cstdint>

namespace gatekeeper {

struct unicode_string {
    uint16_t Length;       
    uint16_t MaximumLength;
    wchar_t* Buffer;
};

// https://en.wikipedia.org/wiki/Fowler%E2%80%93Noll%E2%80%93Vo_hash_function#FNV_offset_basis
inline constexpr uint32_t fnv_prime = 16777619u;
inline constexpr uint32_t fnv_offset_basis = 2166136261u;

// Export name WOW64 and x64 safe fnv-1a with prng seed
// XOR the hash at the end to deter detection/analysis
inline constexpr uint32_t hash(const char* str) {
    uint32_t val = fnv_offset_basis;
    
    for (uint32_t i = 0; str[i] != '\0'; ++i) {
        uint32_t c = static_cast<uint32_t>(static_cast<unsigned char>(str[i]));
        val ^= c;
        val *= fnv_prime;
    }
    return val ^ prng_seed;
}

// Module name WOW64 and x64 safe fnv-1a with prng seed
// XOR the hash at the end to deter detection/analysis
inline constexpr uint32_t hash(const wchar_t* str, uint32_t len) {
    uint32_t val = fnv_offset_basis;
    
    for (uint32_t i = 0; i < len; ++i) {
        uint32_t c = static_cast<uint32_t>(str[i]);
        if (c >= L'A' && c <= L'Z') {
            c += 32;
        }
        
        val ^= c;
        val *= fnv_prime;
    }
    return val ^ prng_seed;
}

struct export_hash {
    uint32_t value = 0;

    constexpr export_hash() = default;
    consteval export_hash(uint32_t val) : value(val) {}

    template <uint32_t N>
    consteval export_hash(const char (&str)[N]) {
        value = hash(str);
    }

    constexpr operator uint32_t() const { return value; }

    constexpr bool operator==(const char* rhs) const {
        return value == hash(rhs);
    }
};

struct module_hash {
    uint32_t value = 0;

    constexpr module_hash() = default;
    consteval module_hash(uint32_t val) : value(val) {}

    template <uint32_t N>
    consteval module_hash(const wchar_t (&str)[N]) {
        value = hash(str, N - 1);
    }

    constexpr operator uint32_t() const { return value; }

    constexpr bool operator==(const unicode_string& rhs) const {
        return value == hash(rhs.Buffer, rhs.Length / sizeof(wchar_t));
    }
};

} // namespace gatekeeper