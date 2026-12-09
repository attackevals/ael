#include <gatekeeper/ssn.hpp>
#include <phnt.h>

namespace gatekeeper {

void sort_by_rva(ssn_entry* entries, uint32_t count) {
    for (uint32_t i = 1; i < count; ++i) {
        ssn_entry key = entries[i];
        ptrdiff_t j = i - 1;
        while (j >= 0 && entries[j].ssn > key.ssn) {
            entries[j + 1] = entries[j];
            j = j - 1;
        }
        entries[j + 1] = key;
    }
}

void index_to_ssn(ssn_entry* entries, uint32_t count) {
    for (uint32_t i = 0; i < count; ++i) {
        entries[i].ssn = static_cast<uint32_t>(i);
    }
}

void sort_by_hash(ssn_entry* entries, uint32_t count) {
    for (uint32_t i = 1; i < count; ++i) {
        ssn_entry key = entries[i];
        ptrdiff_t j = i - 1;
        while (j >= 0 && entries[j].hash > key.hash) {
            entries[j + 1] = entries[j];
            j = j - 1;
        }
        entries[j + 1] = key;
    }
}

// Populate entries with an ordered table of Zw* system call IDs
extern "C" error __cdecl entry(ssn_entry* entries, uint32_t* count) {
    uintptr_t va = 0;
    PLIST_ENTRY head = &NtCurrentPeb()->Ldr->InLoadOrderModuleList;
    
    // Walk loaded modules to find FNV-1A match of ntdll.dll (case-insensitive)
    for (PLIST_ENTRY node = head->Flink; node != head; node = node->Flink) {
        auto entry = reinterpret_cast<PLDR_DATA_TABLE_ENTRY>(node);
        auto name = reinterpret_cast<gatekeeper::unicode_string*>(&entry->BaseDllName);
        if (name->Buffer && module_hash(L"ntdll.dll") == *name) {
            va  = reinterpret_cast<uintptr_t>(entry->DllBase);
            break;
        }
    }
    if (!va) {
        return gatekeeper::error::ntdll_not_found;
    }

    auto dos       = reinterpret_cast<PIMAGE_DOS_HEADER>(va);
    auto nt        = reinterpret_cast<PIMAGE_NT_HEADERS64>(va + dos->e_lfanew);
    auto dir       = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    auto exports   = reinterpret_cast<PIMAGE_EXPORT_DIRECTORY>(va + dir.VirtualAddress);
    auto names     = reinterpret_cast<uint32_t*>(va + exports->AddressOfNames);
    auto ordinals  = reinterpret_cast<uint16_t*>(va + exports->AddressOfNameOrdinals);
    auto functions = reinterpret_cast<uint32_t*>(va + exports->AddressOfFunctions);
    
    // Collect all system call stubs
    for (auto i = 0; i < exports->NumberOfNames; ++i) {
        auto name = reinterpret_cast<const char*>(va + names[i]);
        
        // Match Zw prefix
        if (*reinterpret_cast<const uint16_t*>(name) == 0x775A) {
            if (*count >= gatekeeper::max_ssn_entries) {
                break;
            }
        
            // Temporarily store Function RVA into the .ssn field for sorting
            entries[*count].ssn = functions[ordinals[i]];
            entries[*count].hash = gatekeeper::hash(name);
            ++*count;
        }
    }

    // SSN is the index of RVA sorted system call stubs
    sort_by_rva(entries, *count);

    // Populate SSN field with index of list
    index_to_ssn(entries, *count);
    
    // Sort by FNV-1A hash for binary searches
    sort_by_hash(entries, *count);
    return gatekeeper::error::success;
}

} // namespace gatekeeper
