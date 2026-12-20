#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of VtxCheck::changeToTim() (vaddr 0x3fc86c, 0x134 bytes). Ghidra could not recover the
// in-function jump table (br x13 at 0x3fc8a8), so this is written from the disassembly.
//
// `self` is a vertex/image block header: u32 flags at +0, then a header whose position depends on bit 3.
//   header = (flags & 8) ? self + 0x10 : self + 4;  the block is only converted when *(u32 *)header == 0x30
//   and flags <= 9. flags then selects an entry through the byte table at 0x901d59 (read from the image:
//   {8,0,0,0,54,54,54,54,8,38}); each byte is a branch offset from 0x3fc8ac in instructions:
//     0  -> block A (0x3fc8ac)   flags 1,2,3
//     8  -> block B (0x3fc8cc)   flags 0,8
//     38 -> block C (0x3fc944)   flags 9
//     54 -> return (0x3fc984)    flags 4..7
// All paths locate the pixel descriptor (x, y, w, h as halfwords at +8..+0xb of `d`), reject dimensions
// above 0x800, optionally fill in a missing size word, shift the header up by 4 bytes and set flags = 0x10.

namespace {

template <typename T>
T rd(const unsigned char *p) {
    T v;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

template <typename T>
void wr(unsigned char *p, T v) {
    std::memcpy(p, &v, sizeof(v));
}

enum class Entry { A, B, C, Return };

Entry entry_for_flags(std::uint32_t flags) {
    static const unsigned char table[10] = {8, 0, 0, 0, 54, 54, 54, 54, 8, 38};
    switch (table[flags]) {
        case 0: return Entry::A;
        case 8: return Entry::B;
        case 38: return Entry::C;
        default: return Entry::Return;
    }
}

}  // namespace

void VtxCheck_changeToTim(VtxCheck *self_) {
    auto *self = reinterpret_cast<unsigned char *>(self_);
    const std::uint32_t flags = rd<std::uint32_t>(self);
    const bool bit3 = (flags & 8) != 0;
    unsigned char *const header = bit3 ? self + 0x10 : self + 4;
    if (rd<std::uint32_t>(header) != 0x30 || flags > 9) {
        return;
    }

    unsigned char *desc = nullptr;  // x11 at 0x3fc8d4: descriptor whose halfwords at +8/+10 are width/height
    Entry entry = entry_for_flags(flags);
    if (entry == Entry::Return) {
        return;
    }
    if (entry == Entry::B) {
        if (bit3) {
            entry = Entry::C;
        } else {
            desc = self + 8;
        }
    }
    if (entry == Entry::C) {  // 0x3fc944: bit 3 is set on this path
        if (rd<std::uint16_t>(self + 8) > 0x400 || rd<std::uint16_t>(self + 10) > 0x200) {
            return;
        }
        const std::int16_t depth = rd<std::int16_t>(self + 12);
        if (depth < 1 || depth > 0x800) {
            return;
        }
        if (static_cast<std::uint16_t>(rd<std::uint16_t>(self + 14) - 1) > 0x7ff) {
            return;
        }
        entry = Entry::A;
    }
    if (entry == Entry::A) {  // 0x3fc8ac
        if (!bit3) {
            desc = self + 8;
        } else {
            unsigned char *const base = self + 4;
            const std::uint32_t first = rd<std::uint32_t>(base);
            if (first == 0) {  // 0x3fc988
                const std::int32_t a = rd<std::int16_t>(base + 8);
                const std::int32_t b = rd<std::int16_t>(base + 10);
                desc = base + static_cast<std::uint32_t>(a * b * 2 + 0x10);
            } else {
                desc = base + static_cast<std::uint32_t>(first + 4);
            }
        }
    }

    // 0x3fc8d4
    if (rd<std::uint16_t>(desc + 8) > 0x800 || rd<std::uint16_t>(desc + 10) > 0x800) {
        return;
    }
    if (bit3 && rd<std::uint32_t>(self + 4) == 0) {
        const std::int32_t w = rd<std::int16_t>(self + 0xc);
        const std::int32_t h = rd<std::int16_t>(self + 0xe);
        wr<std::uint32_t>(self + 4, static_cast<std::uint32_t>(w * h * 2 + 0xc));
    }
    // 0x3fc910: a backwards byte copy, self[k + 3] = self[k - 1] for k = shift .. 1, i.e. the first
    // `shift` bytes move up by 4 (over the 0x30 marker word), then flags becomes the TIM id 0x10.
    const long shift = header - self;
    if (shift >= 1) {
        std::memmove(self + 4, self, static_cast<std::size_t>(shift));
    }
    wr<std::uint32_t>(self, 0x10);
}

static lift_fn_register lift_reg_vtx_check_change_to_tim(
    0x3fc86cUL, reinterpret_cast<void *>(static_cast<void (*)(VtxCheck *)>(&VtxCheck_changeToTim)));
