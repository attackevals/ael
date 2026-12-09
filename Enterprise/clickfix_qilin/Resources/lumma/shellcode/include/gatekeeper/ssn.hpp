#pragma once
#include <gatekeeper/hash.hpp>
#include <memory>

namespace gatekeeper {

enum class error {
    success,
    ntdll_not_found,
    populate_ssn_table,
    ssn_not_found
};

inline constexpr size_t max_ssn_entries = 512;
struct alignas(4) ssn_entry {
    uint32_t hash = 0;
    uint32_t ssn  = 0;
};
static_assert(sizeof(ssn_entry) == 8, "ssn_entry must be 8 bytes");
static_assert(max_ssn_entries * sizeof(ssn_entry) <= 4096, "max_ssn_entries larger than memory page");

// WOW64 consumer compiles these as 32 bit pointers. The PIC asm entry reads
// them from the stack into 64 bit registers which zero-extends them back to
// 64 bit pointers. Signature is cross-arch and __cdecl is ignored by x64.
extern "C" error __cdecl entry(ssn_entry* entries, uint32_t* count);
using create_ssn_table_t = decltype(&entry);

class ssn_table {
    std::unique_ptr<ssn_entry[]> m_pool;
    uint32_t m_count = 0;
    error m_error = error::success;

public:
    constexpr ssn_table() noexcept = default;

    ssn_table(const uint8_t* pic) {
        m_pool = std::make_unique<ssn_entry[]>(max_ssn_entries);
        auto create_table = reinterpret_cast<create_ssn_table_t>(pic);
        m_error = create_table(m_pool.get(), &m_count);
    }

    // Binary search for hashed Zw syscall name's SSN
    const uint32_t operator[](export_hash needle) const {
        uint32_t low = 0;
        uint32_t high = m_count - 1;

        while (low <= high) {
            const uint32_t mid = low + (high - low) / 2;
            const uint32_t current = m_pool[mid].hash;

            if (current == needle) {
                return m_pool[mid].ssn;
            }

            if (current < needle) {
                low = mid + 1;
            } 
            else {
                if (mid == 0) break; 
                high = mid - 1;
            }
        }
        return 0;
    }

    [[nodiscard]] explicit operator bool() const noexcept {
        return m_pool != nullptr;
    }

    [[nodiscard]] uint32_t error() const noexcept {
        return static_cast<uint32_t>(m_error);
    }
};

} // namespace gatekeeper

