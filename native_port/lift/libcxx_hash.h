#pragma once

#include <cstdint>

// Hash helpers for the cocos2d hash tables keyed by a Node pointer. The mixing steps mirror the decompiled Scheduler,
// ActionManager, and unscheduleAll lookups, using uint32 arithmetic throughout.
inline std::uint32_t ptr_bucket_hash(const void *target) {
    std::uint64_t word = reinterpret_cast<std::uintptr_t>(target);
    std::uint32_t lo = static_cast<std::uint32_t>(word);
    std::uint32_t hi = static_cast<std::uint32_t>(word >> 32);
    std::uint32_t a = hi - 0x61c88647u;
    std::uint32_t h = ((lo & 0xff000000u) - a) + (lo & 0xff0000u) + (lo & 0xff00u) + (lo & 0xffu) + 0x9f49bac2u;
    h ^= 0x7f76du;
    std::uint32_t b = ((a - h) + 0x1124109u) ^ (h << 8);
    std::uint32_t c = (0xfeedbef7u - (h + b)) ^ (b >> 0xd);
    h = ((h - b) - c) ^ (c >> 0xc);
    b = ((b - c) - h) ^ (h << 0x10);
    c = ((c - h) - b) ^ (b >> 5);
    h = ((h - b) - c) ^ (c >> 3);
    b = ((b - c) - h) ^ (h << 10);
    return ((c - h) - b) ^ (b >> 0xf);
}

// Walks the bucket chain for `target` in a libc++ unordered_map<void *, ...> table struct. The table holds the bucket
// array at +0x00, the bucket count at +0x08, and the node-to-entry offset at +0x20. Each entry stores a key pointer at
// keyOff (whose first word is the target), a tag at tagOff (8 for a target entry), and the next node at nextOff.
// Returns the matching entry, or nullptr.
inline unsigned char *find_ptr_entry(void *table, const void *target, unsigned long keyOff, unsigned long tagOff,
                                     unsigned long nextOff) {
    unsigned char *t = static_cast<unsigned char *>(table);
    unsigned char *buckets = *reinterpret_cast<unsigned char **>(t);
    std::uint32_t mask = static_cast<std::uint32_t>(*reinterpret_cast<std::uint64_t *>(t + 0x08)) - 1u;
    long nodeOffset = *reinterpret_cast<long *>(t + 0x20);
    long node = *reinterpret_cast<long *>(buckets + static_cast<unsigned long>(ptr_bucket_hash(target) & mask) * 0x10);
    while (node != 0) {
        unsigned char *entry = reinterpret_cast<unsigned char *>(node - nodeOffset);
        if (*reinterpret_cast<int *>(entry + tagOff) == 8 &&
            *reinterpret_cast<const void *const *>(*reinterpret_cast<unsigned char *const *>(entry + keyOff)) == target) {
            return entry;
        }
        node = *reinterpret_cast<long *>(entry + nextOff);
    }
    return nullptr;
}
