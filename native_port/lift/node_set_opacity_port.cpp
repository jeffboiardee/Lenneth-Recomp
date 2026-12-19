#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Node opacity functions: setOpacity (ELF 0x702b5c), updateCascadeOpacity (0x702c30),
// isCascadeOpacityEnabled (0x702bf8), and updateDisplayedOpacity (0x702b70).
// setOpacity stores the opacity twice, then tail-calls the virtual slot at +0x4f0 with this.

namespace {

constexpr unsigned long kOpacityOffset = 0x1f0;
constexpr unsigned long kOpacityMirrorOffset = 0x1f1;
constexpr unsigned long kUpdateOpacitySlot = 0x4f0;
constexpr unsigned long kParentOffset = 0x178;
constexpr unsigned long kSetOpacitySlot = 0x488;
constexpr unsigned long kParentIsCascadeSlot = 0x490;
constexpr unsigned long kParentOpacitySlot = 0x478;
constexpr unsigned long kCascadeOpacityFlagOffset = 0x1f9;
constexpr unsigned long kUpdateDisplayedSlot = 0x510;
constexpr unsigned long kChildrenBeginOffset = 0x160;
constexpr unsigned long kChildrenEndOffset = 0x168;

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

void node_set_opacity(void *self, unsigned char opacity) {
    *(static_cast<unsigned char *>(self) + kOpacityMirrorOffset) = opacity;
    *(static_cast<unsigned char *>(self) + kOpacityOffset) = opacity;
    lift_icall(vtable_slot(self, kUpdateOpacitySlot), self);
}

void node_update_cascade_opacity(void *self) {
    void *parent = *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + kParentOffset);
    unsigned long opacity = 0xff;
    if (parent != nullptr && (lift_icall(vtable_slot(parent, kParentIsCascadeSlot), parent) & 1) != 0) {
        opacity = static_cast<std::uint32_t>(lift_icall(vtable_slot(parent, kParentOpacitySlot), parent));
    }
    lift_icall(vtable_slot(self, kSetOpacitySlot), self, opacity);
}

unsigned char node_is_cascade_opacity_enabled(void *self) {
    return *(static_cast<unsigned char *>(self) + kCascadeOpacityFlagOffset);
}

void node_update_displayed_opacity(void *self, unsigned char opacity) {
    auto *bytes = static_cast<unsigned char *>(self);
    bytes[kOpacityOffset] = static_cast<unsigned char>(
        static_cast<int>(static_cast<double>(static_cast<unsigned>(bytes[kOpacityMirrorOffset]) * opacity) / 255.0));
    lift_icall(vtable_slot(self, kUpdateDisplayedSlot), self);
    if (bytes[kCascadeOpacityFlagOffset] != 0) {
        auto *children_begin = *reinterpret_cast<void ***>(bytes + kChildrenBeginOffset);
        auto *children_end = *reinterpret_cast<void ***>(bytes + kChildrenEndOffset);
        for (void **child = children_begin; child != children_end; ++child) {
            lift_icall(vtable_slot(*child, kSetOpacitySlot), *child, static_cast<unsigned long>(bytes[kOpacityOffset]));
        }
    }
}

}  // namespace

static lift_fn_register lift_reg_node_set_opacity(0x702b5cUL, reinterpret_cast<void *>(&node_set_opacity));
static lift_fn_register lift_reg_node_update_cascade_opacity(0x702c30UL,
                                                             reinterpret_cast<void *>(&node_update_cascade_opacity));
static lift_fn_register lift_reg_node_is_cascade_opacity_enabled(
    0x702bf8UL, reinterpret_cast<void *>(&node_is_cascade_opacity_enabled));
static lift_fn_register lift_reg_node_update_displayed_opacity(0x702b70UL,
                                                               reinterpret_cast<void *>(&node_update_displayed_opacity));
