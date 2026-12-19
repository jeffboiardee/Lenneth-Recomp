#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Node::updateCascadeColor() (ELF 0x702e10). The color comes from the parent's displayed
// color when the parent reports cascade color (vtable +0x4c0), and from white otherwise. The result is passed to
// the virtual updateDisplayedColor slot at +0x4b8.

namespace {

constexpr unsigned long kParentOffset = 0x178;
constexpr unsigned long kParentIsCascadeColorSlot = 0x4c0;
constexpr unsigned long kParentDisplayedColorSlot = 0x4a8;
constexpr unsigned long kUpdateDisplayedColorSlot = 0x4b8;

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

void node_update_cascade_color(void *self) {
    unsigned char color[3];
    const auto *white = reinterpret_cast<const unsigned char *>(lift_load(&PTR_WHITE_00bc3bb8, 0, 8));
    std::memcpy(color, white, sizeof color);

    void *parent = *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + kParentOffset);
    if (parent != nullptr && (lift_icall(vtable_slot(parent, kParentIsCascadeColorSlot), parent) & 1) != 0) {
        const auto *parent_color =
            reinterpret_cast<const unsigned char *>(lift_icall(vtable_slot(parent, kParentDisplayedColorSlot), parent));
        std::memcpy(color, parent_color, sizeof color);
    }

    lift_icall(vtable_slot(self, kUpdateDisplayedColorSlot), self, color);
}

}  // namespace

static lift_fn_register lift_reg_node_update_cascade_color(0x702e10UL,
                                                           reinterpret_cast<void *>(&node_update_cascade_color));
