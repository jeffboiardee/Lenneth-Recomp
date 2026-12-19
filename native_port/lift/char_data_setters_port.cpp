#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of FontCharManager::CHAR_DATA::setOpacity(int) (ELF 0x3ccb3c) and setAnchor(Vec2 const&)
// (ELF 0x3cd614). Offsets come from analysis/text_decomp/. The setOpacity disassembly confirms the
// child-sprite argument for the +0x10 call is the clamped opacity, which the decompile drops.

namespace {

void *vslot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + off);
}

void *field(const unsigned char *self, unsigned long off) {
    return *reinterpret_cast<void *const *>(self + off);
}

void char_data_set_opacity(unsigned char *self, int value) {
    const bool forced = LIFT_DATA_PTR_BYTE(0xac31c8) != 0;
    if (static_cast<unsigned>(self[0xb8]) == static_cast<unsigned>(value) && !forced) {
        return;
    }
    const std::uint8_t opacity = value >= 0xff ? 0xff : value < 0 ? 0 : static_cast<std::uint8_t>(value);
    self[0xb8] = opacity;

    if (void *s = field(self, 0x10)) {
        lift_icall(vslot(s, 0x480), s, static_cast<unsigned long>(opacity));
    }
    if (void *s = field(self, 0x18)) {
        const unsigned product = static_cast<unsigned>(self[0xb9]) * opacity;
        lift_icall(vslot(s, 0x480), s, static_cast<unsigned long>(product / 0xff));
    }
    for (unsigned long off = 0x20; off <= 0x58; off += 8) {
        if (void *s = field(self, off)) {
            lift_icall(vslot(s, 0x480), s, static_cast<unsigned long>(opacity));
        }
    }
}

void char_data_set_anchor(unsigned char *self, const float *anchor) {
    float cur_x;
    float cur_y;
    std::memcpy(&cur_x, self + 0xac, 4);
    std::memcpy(&cur_y, self + 0xb0, 4);
    const bool forced = LIFT_DATA_PTR_BYTE(0xac31c8) != 0;
    if (cur_x == anchor[0] && cur_y == anchor[1] && !forced) {
        return;
    }
    void *const first = field(self, 0x10);
    if (first == nullptr) {
        return;
    }
    std::memcpy(self + 0xac, &anchor[0], 4);
    self[0xbc] = 1;
    std::memcpy(self + 0xb0, &anchor[1], 4);
    lift_icall(vslot(first, 0x138), first, anchor);

    for (unsigned long off = 0x18; off <= 0x58; off += 8) {
        if (void *s = field(self, off)) {
            lift_icall(vslot(s, 0x138), s, anchor);
        }
    }
}

std::uint64_t char_data_set_opacity_entry(void *self, int value) {
    char_data_set_opacity(static_cast<unsigned char *>(self), value);
    return 0;
}

std::uint64_t char_data_set_anchor_entry(void *self, const void *anchor) {
    char_data_set_anchor(static_cast<unsigned char *>(self), static_cast<const float *>(anchor));
    return 0;
}

static lift_fn_register lift_reg_char_data_set_opacity(0x3ccb3cUL, reinterpret_cast<void *>(&char_data_set_opacity_entry));
static lift_fn_register lift_reg_char_data_set_anchor(0x3cd614UL, reinterpret_cast<void *>(&char_data_set_anchor_entry));

}  // namespace
