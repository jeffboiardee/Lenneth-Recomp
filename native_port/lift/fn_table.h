#pragma once

// Maps original code addresses (vaddr in libMyGame.so) to host functions. Function pointers
// in the data image hold original vaddrs, so indirect calls resolve through this table.
#include <cstdio>
#include <cstdlib>
#include <unordered_map>

inline std::unordered_map<unsigned long, void *> &lift_fn_table() {
    static std::unordered_map<unsigned long, void *> table;
    return table;
}

struct lift_fn_register {
    // Two bodies registered at one vaddr means static-init order picks the winner, so it is reported.
    lift_fn_register(unsigned long vaddr, void *fn) {
        void *&slot = lift_fn_table()[vaddr];
        if (slot != nullptr && slot != fn) {
            std::fprintf(stderr, "lift: duplicate registration for vaddr 0x%lx\n", vaddr);
        }
        slot = fn;
    }
};

// Aborts on unknown targets: the vaddr is printed so the missing function can be lifted or ported.
// Values above 4 GiB cannot be original vaddrs; they are host code addresses (lift_code_addr labels)
// stored at runtime, so they are returned unchanged.
// The last fatal message, also written into crash.log by the host's crash handler (src/game_main.cpp).
extern "C" char lift_fatal_note[256];

static inline void *lift_resolve(unsigned long vaddr) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it != table.end()) {
        return it->second;
    }
    if (vaddr >= (1UL << 32)) {
        return reinterpret_cast<void *>(vaddr);
    }
    std::fflush(stdout);
    std::fprintf(stderr, "lift: no host function registered for vaddr 0x%lx\n", vaddr);
    std::snprintf(lift_fatal_note, sizeof lift_fatal_note, "lift: no host function registered for vaddr 0x%lx", vaddr);
    std::abort();
}
