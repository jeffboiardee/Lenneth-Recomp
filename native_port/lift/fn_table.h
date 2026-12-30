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

// Lifted code resolves on every indirect call, so each thread keeps the recent ones: a pointer to the table's entry
// (the map never moves its values, and no entry is erased), so a port that replaces a function later is still seen.
// The thread-local is only a pointer: each source file that includes this gets storage for it on macOS, even shared as an
// inline variable, and a whole cache there came to hundreds of megabytes per thread.
struct lift_resolved {
    unsigned long vaddr;
    void *const *slot;
};

inline void *lift_resolve(unsigned long vaddr) {
    static thread_local lift_resolved *cache = nullptr;  // kept for the thread's life
    if (cache == nullptr) {
        cache = static_cast<lift_resolved *>(std::calloc(8192, sizeof *cache));
        if (cache == nullptr) std::abort();
    }
    lift_resolved &c = cache[(vaddr >> 2) & 8191];
    if (c.vaddr == vaddr && c.slot != nullptr) {
        return *c.slot;
    }
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it != table.end()) {
        c = {vaddr, &it->second};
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
