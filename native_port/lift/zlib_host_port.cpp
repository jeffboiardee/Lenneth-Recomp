#include <zlib.h>

#include "native_port/lift/fn_table.h"

// The game's zlib 1.2.8 entry points, bound by address to the system zlib.
//
// C callers already link to the system libz by name (the lifted zlib set is excluded in CMakeLists.txt). Code that
// asm2c converts calls through the function table by address instead, for example
// CSplitDecompress::DecodeSub -> uncompress, so those addresses are registered here. The public zlib ABI (z_stream
// layout, uLong, the inflateInit_ version/size check) is the same on Android arm64 and the LP64 hosts, and a stream
// is only ever touched through one zlib, so the system library can stand in for the whole set.

namespace {

struct zlib_binding {
    unsigned long vaddr;
    void *fn;
};

const zlib_binding kZlibBindings[] = {
    {0x8bf6f4UL, reinterpret_cast<void *>(&uncompress)},
    {0x8b9f24UL, reinterpret_cast<void *>(&inflate)},
    {0x8b9ea4UL, reinterpret_cast<void *>(&inflateInit_)},
    {0x8b9d9cUL, reinterpret_cast<void *>(&inflateInit2_)},
    {0x8bc25cUL, reinterpret_cast<void *>(&inflateEnd)},
    {0x8b9cd0UL, reinterpret_cast<void *>(&inflateReset)},
    {0x8b9cf4UL, reinterpret_cast<void *>(&inflateReset2)},
    {0x8bc34cUL, reinterpret_cast<void *>(&inflateSetDictionary)},
    {0x8bc500UL, reinterpret_cast<void *>(&inflateGetHeader)},
    {0x8b7e20UL, reinterpret_cast<void *>(&deflate)},
    {0x8b9a90UL, reinterpret_cast<void *>(&deflateInit_)},
    {0x8b97e8UL, reinterpret_cast<void *>(&deflateInit2_)},
    {0x8b96f8UL, reinterpret_cast<void *>(&deflateEnd)},
    {0x8b597cUL, reinterpret_cast<void *>(&crc32)},
    {0x8b50f0UL, reinterpret_cast<void *>(&adler32)},
};

struct zlib_registrar {
    zlib_registrar() {
        for (const zlib_binding &b : kZlibBindings) lift_fn_register(b.vaddr, b.fn);
    }
};

const zlib_registrar kZlibRegistrar;

}  // namespace
