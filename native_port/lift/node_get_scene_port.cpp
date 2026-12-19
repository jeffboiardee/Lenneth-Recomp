#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Node::getScene() const (Ghidra 0x6ff6f4), verified against the disassembly.
// It walks _parent (+0x178) to the root and returns the root when it is a Scene. The __dynamic_cast
// is replaced by a vtable comparison, matching the Scene check in director_run_scene_port.cpp.

#define PTR_vtable_00bc07c8 LIFT_DATA_AT(0xac07c8)

namespace {

constexpr unsigned long kParent = 0x178;

std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

void *cocos2d_Node_getScene(unsigned char *self) {
    unsigned char *node = *reinterpret_cast<unsigned char **>(self + kParent);
    if (node == nullptr) {
        return nullptr;
    }
    for (;;) {
        unsigned char *parent = *reinterpret_cast<unsigned char **>(node + kParent);
        if (parent == nullptr) {
            break;
        }
        node = parent;
    }
    std::uint64_t vptr = *reinterpret_cast<std::uint64_t *>(node);
    return vptr == vtable_value(&PTR_vtable_00bc07c8) ? node : nullptr;
}

static lift_fn_register lift_reg_node_get_scene(0x6ff6f4UL, reinterpret_cast<void *>(&cocos2d_Node_getScene));

}  // namespace
