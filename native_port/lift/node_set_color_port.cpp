#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Node::setColor(Color3B const&) (ELF 0x702ce4). Color3B is r, g, b bytes. The color is
// stored twice: the real color at +0x1f2 and the displayed color at +0x1f5. Then the virtual slot at +0x500 is
// called with this.

namespace {

constexpr unsigned long kColorOffset = 0x1f2;
constexpr unsigned long kDisplayedColorOffset = 0x1f5;
constexpr unsigned long kCascadeColorEnabledOffset = 0x1f8;
constexpr unsigned long kChildrenBeginOffset = 0x160;
constexpr unsigned long kChildrenEndOffset = 0x168;
constexpr unsigned long kUpdateDisplayedColorSlot = 0x500;
constexpr unsigned long kCascadeColorDisabledSlot = 0x508;
constexpr unsigned long kUpdateChildColorSlot = 0x4b8;
constexpr unsigned long kUpdateDisplayedOpacitySlot = 0x510;

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

void node_set_color(void *self, const unsigned char *color) {
    auto *bytes = static_cast<unsigned char *>(self);
    std::memcpy(bytes + kDisplayedColorOffset, color, 2);
    bytes[kDisplayedColorOffset + 2] = color[2];
    std::memcpy(bytes + kColorOffset, color, 2);
    bytes[kColorOffset + 2] = color[2];
    lift_icall(vtable_slot(self, kUpdateDisplayedColorSlot), self);
}

// Node::updateDisplayedColor(Color3B const&) (ELF 0x702d14). Each channel is scaled by the displayed channel and
// divided by 255 with truncation. Then vtable +0x510 runs, and the scaled color is pushed to children when cascade
// color is enabled.
void node_update_displayed_color(void *self, const unsigned char *color) {
    auto *bytes = static_cast<unsigned char *>(self);
    bytes[kColorOffset] = static_cast<unsigned char>(color[0] * bytes[kDisplayedColorOffset] / 255);
    bytes[kColorOffset + 1] = static_cast<unsigned char>(color[1] * bytes[kDisplayedColorOffset + 1] / 255);
    bytes[kColorOffset + 2] = static_cast<unsigned char>(color[2] * bytes[kDisplayedColorOffset + 2] / 255);
    lift_icall(vtable_slot(self, kUpdateDisplayedOpacitySlot), self);
    if (bytes[kCascadeColorEnabledOffset] == 0) {
        return;
    }
    void **begin = *reinterpret_cast<void ***>(bytes + kChildrenBeginOffset);
    void **end = *reinterpret_cast<void ***>(bytes + kChildrenEndOffset);
    for (void **it = begin; it != end; ++it) {
        lift_icall(vtable_slot(*it, kUpdateChildColorSlot), *it, bytes + kColorOffset);
    }
}

// Node::isCascadeColorEnabled() const (ELF 0x702dd8).
std::uint32_t node_is_cascade_color_enabled(void *self) {
    return *(static_cast<unsigned char *>(self) + kCascadeColorEnabledOffset);
}

// Node::setCascadeColorEnabled(bool) (ELF 0x702de0). Does nothing when the flag is unchanged. Otherwise it stores
// the flag, then calls the virtual slot at +0x500 when enabled or +0x508 when disabled.
void node_set_cascade_color_enabled(void *self, bool enabled) {
    auto *bytes = static_cast<unsigned char *>(self);
    const unsigned char flag = enabled ? 1 : 0;
    if (bytes[kCascadeColorEnabledOffset] == flag) {
        return;
    }
    bytes[kCascadeColorEnabledOffset] = flag;
    lift_icall(vtable_slot(self, enabled ? kUpdateDisplayedColorSlot : kCascadeColorDisabledSlot), self);
}

}  // namespace

static lift_fn_register lift_reg_node_set_color(0x702ce4UL, reinterpret_cast<void *>(&node_set_color));
static lift_fn_register lift_reg_node_update_displayed_color(0x702d14UL,
                                                            reinterpret_cast<void *>(&node_update_displayed_color));
static lift_fn_register lift_reg_node_is_cascade_color_enabled(
    0x702dd8UL, reinterpret_cast<void *>(&node_is_cascade_color_enabled));
static lift_fn_register lift_reg_node_set_cascade_color_enabled(
    0x702de0UL, reinterpret_cast<void *>(&node_set_cascade_color_enabled));
