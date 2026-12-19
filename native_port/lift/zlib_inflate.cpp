// Hand port of zlib 1.2.8 inflateInit2_ (Ghidra 0x9b9d9c) and inflateEnd (Ghidra 0x9bc25c).
// The lifted bodies called zalloc/zfree through `code *` locals, which the generator cannot
// express. Stream and state fields are read at the byte offsets the decompile uses.
// Not included from ghidra_shim.h, whose variadic inflateEnd(...) would clash with these definitions.
#include <cstdlib>

namespace {

using ZAlloc = void *(*)(void *opaque, unsigned int items, unsigned int size);
using ZFree = void (*)(void *opaque, void *address);

void *default_zalloc(void *, unsigned int items, unsigned int size) {
    return std::malloc(static_cast<unsigned int>(items * size));
}

void default_zfree(void *, void *address) { std::free(address); }

template <class T>
T &field(void *base, unsigned long offset) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + offset);
}

constexpr unsigned long kStateSize = 0x1bf0;

}  // namespace

extern "C" unsigned long inflateReset2(void *strm, unsigned int windowBits);

extern "C" int inflateInit2_(void *strm, unsigned int windowBits, const char *version, int streamSize) {
    if (version == nullptr || version[0] != '1' || streamSize != 0x70) {
        return -6;
    }
    if (strm == nullptr) {
        return -2;
    }
    field<unsigned long>(strm, 0x30) = 0;
    if (field<ZAlloc>(strm, 0x40) == nullptr) {
        field<void *>(strm, 0x50) = nullptr;
        field<ZAlloc>(strm, 0x40) = default_zalloc;
    }
    if (field<ZFree>(strm, 0x48) == nullptr) {
        field<ZFree>(strm, 0x48) = default_zfree;
    }
    void *state = field<ZAlloc>(strm, 0x40)(field<void *>(strm, 0x50), 1, kStateSize);
    if (state == nullptr) {
        return -4;
    }
    field<void *>(strm, 0x38) = state;
    field<void *>(state, 0x40) = nullptr;
    unsigned long reset = inflateReset2(strm, windowBits);
    if (reset != 0) {
        field<ZFree>(strm, 0x48)(field<void *>(strm, 0x50), state);
        field<void *>(strm, 0x38) = nullptr;
        return static_cast<int>(reset);
    }
    return 0;
}

// The Ghidra decompile of 0x9b9ea4 dropped these parameters and forwarded a truncated argument list.
extern "C" int inflateInit_(void *strm, const char *version, int streamSize) {
    return inflateInit2_(strm, 15, version, streamSize);
}

extern "C" int inflateEnd(void *strm) {
    if (strm == nullptr || field<void *>(strm, 0x38) == nullptr || field<ZFree>(strm, 0x48) == nullptr) {
        return -2;
    }
    if (field<void *>(field<void *>(strm, 0x38), 0x40) != nullptr) {
        field<ZFree>(strm, 0x48)(field<void *>(strm, 0x50), field<void *>(field<void *>(strm, 0x38), 0x40));
    }
    field<ZFree>(strm, 0x48)(field<void *>(strm, 0x50), field<void *>(strm, 0x38));
    field<void *>(strm, 0x38) = nullptr;
    return 0;
}
