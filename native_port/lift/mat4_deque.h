#pragma once

#include <cstddef>
#include <cstring>
#include <new>

// Helpers for the NDK libc++ std::deque<Mat4> objects that back the Director matrix stacks. Each deque is 0x30 bytes:
// {mapAlloc, mapBegin, mapEnd, mapCap, start, size}. Elements are 0x40-byte Mat4 values stored in 64-element blocks.
namespace lift_mat4_deque {

constexpr unsigned long kMatBytes = 0x40;
constexpr unsigned long kBlockElems = 64;
constexpr unsigned long kBlockBytes = kBlockElems * kMatBytes;

struct DequeMat4 {
    void **mapAlloc;
    void **mapBegin;
    void **mapEnd;
    void **mapCap;
    unsigned long start;
    unsigned long size;
};
static_assert(sizeof(DequeMat4) == 0x30, "deque layout");

inline const float *identity() {
    static const float m[16] = {1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f};
    return m;
}

inline unsigned long lastIndex(const DequeMat4 *d) {
    std::size_t mapBytes = reinterpret_cast<unsigned char *>(d->mapEnd) - reinterpret_cast<unsigned char *>(d->mapBegin);
    return mapBytes ? mapBytes * 8 - 1 : 0;
}

inline void addBackCapacity(DequeMat4 *d) {
    if (d->mapEnd == d->mapCap) {
        unsigned long n = static_cast<unsigned long>(d->mapEnd - d->mapBegin);
        unsigned long newCap = n ? 2 * n : 1;
        void **map = static_cast<void **>(::operator new(newCap * sizeof(void *)));
        for (unsigned long i = 0; i < n; ++i) {
            map[i] = d->mapBegin[i];
        }
        ::operator delete(d->mapAlloc);
        d->mapAlloc = map;
        d->mapBegin = map;
        d->mapEnd = map + n;
        d->mapCap = map + newCap;
    }
    *d->mapEnd = ::operator new(kBlockBytes);
    ++d->mapEnd;
}

inline void popBack(DequeMat4 *d) {
    unsigned long oldSize = d->size;
    unsigned long last = lastIndex(d);
    d->size = oldSize - 1;
    // Free the trailing block once more than 127 slots are spare behind the new back element.
    if ((last - (oldSize + d->start)) + 1 > 0x7f) {
        ::operator delete(d->mapEnd[-1]);
        d->mapEnd -= 1;
    }
}

inline void clear(DequeMat4 *d) {
    while (d->size != 0) {
        popBack(d);
    }
}

inline void pushBack(DequeMat4 *d, const float *m) {
    if (d->mapBegin == d->mapEnd) {
        d->start = 0;
        addBackCapacity(d);
    } else if (d->start + d->size == lastIndex(d)) {
        addBackCapacity(d);
    }
    unsigned long g = d->start + d->size;
    unsigned char *block = static_cast<unsigned char *>(d->mapBegin[g / kBlockElems]);
    std::memcpy(block + (g % kBlockElems) * kMatBytes, m, kMatBytes);
    d->size += 1;
}

// Replaces the back element in place, as Director::setProjection does.
inline void overwriteBack(DequeMat4 *d, const float *m) {
    unsigned long g = d->start + d->size - 1;
    unsigned char *block = static_cast<unsigned char *>(d->mapBegin[g / kBlockElems]);
    std::memcpy(block + (g % kBlockElems) * kMatBytes, m, kMatBytes);
}

}  // namespace lift_mat4_deque
