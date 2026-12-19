#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of xpLibpad::GetAnalogPosition(int, int*, int*, int*, int*) (ELF 0x3ea240), from the disassembly. The
// generated body (0x4ea240) dereferences the byte-typed DAT_ globals as pointers. Pad state globals (vaddr):
//   0xb25f24 / 0xb25f28  right stick raw X / Y (int)       0xb25f5c / 0xb25f60  right stick centre X / Y (int)
//   0xb25f54 / 0xb25f58  left stick X / Y, signed (int)     0xb25f50             dead zone (byte)
//   0xb25f64 / 0xb25f68 / 0xb25f6c / 0xb25f70  per-axis limits (byte): LX, LY, RX, RY
// Pad 0 only; any other pad zeroes the outputs and returns 0. Left-stick outputs keep the original's inverted sign.
namespace {

int rd_int(unsigned long vaddr) {
    int v;
    std::memcpy(&v, &LIFT_DATA_AT(vaddr), sizeof v);
    return v;
}

int rd_byte(unsigned long vaddr) { return static_cast<unsigned char>(LIFT_DATA_AT(vaddr)); }

int clamp_limit(int r, int limit) {
    if (r > limit) r = limit;
    if (r < -limit) r = -limit;
    return r;
}

// Left stick axis (0x3ea25c-0x3ea2c4): inside the dead zone 0; otherwise the distance past it, sign inverted.
int left_axis(int v, int dz) {
    int a = v < 0 ? -v : v;
    if (a < dz) return 0;
    int n = -v;
    return n >= 1 ? n - dz : dz - v;
}

// Right stick axis (0x3ea320-0x3ea380): distance of (raw - centre) from 0x80, dead zone removed, signed.
int right_axis(int raw, int centre, int dz) {
    int t = raw - centre;
    int d = t - 0x80;
    int m = d >= 0 ? d : 0x80 - t;
    if (m < dz) return 0;
    return d > 0 ? d - dz : d + dz;
}

}  // namespace

undefined8 xpLibpad_GetAnalogPosition(int pad, int *lx, int *ly, int *rx, int *ry) {
    if (pad != 0) {
        *lx = 0;
        *ly = 0;
        *rx = 0;
        *ry = 0;
        return 0;
    }
    const int dz = rd_byte(0xb25f50);
    int v = clamp_limit(left_axis(rd_int(0xb25f54), dz), rd_byte(0xb25f64));
    if (lx) *lx = v;
    v = clamp_limit(left_axis(rd_int(0xb25f58), dz), rd_byte(0xb25f68));
    if (ly) *ly = v;
    v = clamp_limit(right_axis(rd_int(0xb25f24), rd_int(0xb25f5c), dz), rd_byte(0xb25f6c));
    if (rx) *rx = v;
    v = clamp_limit(right_axis(rd_int(0xb25f28), rd_int(0xb25f60), dz), rd_byte(0xb25f70));
    if (ry) *ry = v;
    return 1;
}

static lift_fn_register lift_reg_xp_libpad_get_analog_position(
    0x3ea240UL, reinterpret_cast<void *>(
                    static_cast<undefined8 (*)(int, int *, int *, int *, int *)>(&xpLibpad_GetAnalogPosition)));
