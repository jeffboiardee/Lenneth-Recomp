#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand ports of the xpLibpad (PS1 pad emulation) core, from the disassembly; none had generated bodies:
//   padInfo 0x3ea0dc, xpPadUpdateData 0x3ea100, VSyncProc 0x3ea12c, GetPadStatus 0x3ea458.
// (GetPadStockStatus/SingleStatus/RepeatStatus 0x3ea46c/0x3ea480/0x3ea494 and Init/InitPad are generated.)
//
// Buttons use the PsyQ libpad layout: L2 0x1, R2 0x2, L1 0x4, R1 0x8, triangle 0x10, circle 0x20, cross 0x40,
// square 0x80, select 0x100, start 0x800, up 0x1000, right 0x2000, down 0x4000, left 0x8000.
//
// Pad 0 state block at vaddr 0xb25f10 (pad 1 reads a zeroed block at 0xb25ef0):
//   +0x00 previous   +0x04 current   +0x08 single (pressed this frame)   +0x0c released   +0x10 repeat
//   +0x14/+0x18 analog x/y   +0x1c repeat counter
// Input latch at 0xb25f30: +0x00 previous raw, +0x04 raw buttons, +0x14/+0x18 analog x/y (bytes, 0x80 = centre).
// Repeat delay (frames) at 0xaf6030 (set by SetPadRepeatTime).
namespace {

constexpr unsigned long kPad = 0xb25f10;
constexpr unsigned long kPadOther = 0xb25ef0;
constexpr unsigned long kLatch = 0xb25f30;
constexpr unsigned long kRepeatTime = 0xaf6030;
constexpr unsigned long kFrameIsDraw = 0x3ebbf4;

std::uint32_t &word(unsigned long vaddr) { return *reinterpret_cast<std::uint32_t *>(&LIFT_DATA_AT(vaddr)); }

void *pad_info(unsigned int pad) { return pad == 0 ? &LIFT_DATA_AT(kPad) : &LIFT_DATA_AT(kPadOther); }

// START is masked off: the game never sees it from the pad.
void pad_update_data(int pad, unsigned int buttons, unsigned char x, unsigned char y) {
    if (pad != 0) return;
    word(kLatch + 0x0) = word(kLatch + 0x4);
    word(kLatch + 0x4) = buttons & 0xfffff7ffu;
    word(kLatch + 0x14) = x;
    word(kLatch + 0x18) = y;
}

void vsync_proc() {
    const std::uint32_t prev = word(kPad + 0x4);
    const std::uint32_t now = word(kLatch + 0x4);
    word(kPad + 0x0) = prev;
    word(kPad + 0x4) = now;
    std::memcpy(&LIFT_DATA_AT(kPad + 0x14), &LIFT_DATA_AT(kLatch + 0x14), 8);
    const std::uint32_t pressed = now & ~prev;
    word(kPad + 0x0c) = prev & ~now;
    word(kPad + 0x10) = pressed;
    word(kPad + 0x08) = pressed;

    std::uint32_t &counter = word(kPad + 0x1c);
    if (now != prev || now == 0) {
        counter = 0;
        return;
    }
    counter += 1;
    if (counter != word(kRepeatTime)) return;
    if ((lift_fcall(kFrameIsDraw) & 1) != 0) {
        word(kPad + 0x10) |= word(kPad + 0x4);
        counter = word(kRepeatTime) - 4;
    } else {
        counter -= 1;
    }
}

unsigned int get_pad_status(unsigned int pad) { return pad == 0 ? word(kPad + 0x4) : 0; }

}  // namespace

static lift_fn_register lift_reg_xp_pad_info(0x3ea0dcUL, reinterpret_cast<void *>(&pad_info));
static lift_fn_register lift_reg_xp_pad_update_data(0x3ea100UL, reinterpret_cast<void *>(&pad_update_data));
static lift_fn_register lift_reg_xp_vsync_proc(0x3ea12cUL, reinterpret_cast<void *>(&vsync_proc));
static lift_fn_register lift_reg_xp_get_pad_status(0x3ea458UL, reinterpret_cast<void *>(&get_pad_status));
