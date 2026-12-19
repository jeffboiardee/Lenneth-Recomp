#pragma once

// Inline VirtualPad construction, shared by the callers that the decompile inlines it into. The singleton lives in
// zeroed .bss; its 0x174-byte block is zeroed and the nonzero fields are written. Only the first call constructs.

#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"

#define PTR_vtable_00bc4a28 LIFT_DATA_AT(0xac4a28)

inline void construct_virtual_pad_once(unsigned char *vpad) {
    static bool constructed = false;
    if (constructed) {
        return;
    }
    constructed = true;
    std::memset(vpad, 0, 0x174);
    *reinterpret_cast<std::uint64_t *>(vpad) = lift_load(&PTR_vtable_00bc4a28, 0, 8) + 0x10;
    *reinterpret_cast<std::uint32_t *>(vpad + 0x1a) = 0x80808080u;
    *reinterpret_cast<std::uint64_t *>(vpad + 0x94) = 0x43f0000043f00000ull;
    *reinterpret_cast<std::uint64_t *>(vpad + 0x9c) = 0x43f0000043f00000ull;
    *reinterpret_cast<std::uint64_t *>(vpad + 0x154) = 0xcu;
    *reinterpret_cast<std::uint32_t *>(vpad + 0x15d) = 0x101u;
}
