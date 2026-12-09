#pragma once
#include <gatekeeper/translate.hpp>
#include <cstdint>
#include <utility>

namespace gatekeeper {

struct alignas(8) syscall_ctx {
    uint64_t rax;      // SSN
    uint64_t r10;      // Parameter 1
    uint64_t rdx;      // Parameter 2
    uint64_t r8;       // Parameter 3
    uint64_t r9;       // Parameter 4
    uint64_t stack[7]; // Parameters 5 through 11
};
static_assert(sizeof(syscall_ctx) == 96, "syscall_ctx must be 96 bytes");
static_assert(alignof(syscall_ctx) == 8, "syscall_ctx must be 8-byte aligned for x64 transition");

// Pointer to our direct syscall PIC
using direct_syscall_t = uint32_t(__stdcall*)(syscall_ctx* ctx);
inline direct_syscall_t g_syscall = nullptr;
inline void initalize_syscall_stub(const uint8_t* pic) {
    g_syscall = reinterpret_cast<direct_syscall_t>(pic);
}

// Translate WOW64 parameters into x64 calling convention and directly
// execute a syscall instruction
template <typename... Args>
uint32_t translate_syscall(uint32_t ssn, Args&&... args32) {
    uint64_t args64[] = { translate(std::forward<Args>(args32))... };
    size_t count = sizeof...(Args);

    // Set the syscall SSN
    syscall_ctx ctx = { .rax = ssn };

    // x64 calling convention
    switch (count) {
        default:
        case 4: ctx.r9  = args64[3]; [[fallthrough]];
        case 3: ctx.r8  = args64[2]; [[fallthrough]];
        case 2: ctx.rdx = args64[1]; [[fallthrough]];
        case 1: ctx.r10 = args64[0]; [[fallthrough]];
        case 0: break;
    }

    // 8-byte aligned stack arguments
    for (size_t i = 4; i < count && i < 11; ++i) {
        ctx.stack[i - 4] = args64[i];
    }

    // Call the WOW64 -> x64 direct syscall ASM
    return g_syscall(&ctx);
}

class syscall {
    uint32_t m_ssn = 0;

public:
    syscall(uint32_t ssn) : m_ssn(ssn) {}

    // Default constructor so we can include gatekeeper::syscall in structs
    syscall() : m_ssn(0) {}

    template <typename... Args>
    uint32_t operator()(Args&&... args) const {
        return translate_syscall(m_ssn, std::forward<Args>(args)...);
    }

    explicit operator bool() const {
        return m_ssn != 0;
    }
};

} // namespace gatekeeper

