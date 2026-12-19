#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Node::removeChild(Node *, bool) (vaddr 0x700b8c), Node::detachChild(Node *, long, bool)
// (0x700c04), Node::removeFromParent() (0x700b58) and Node::removeFromParentAndCleanup(bool) (0x700b68), from the
// disassembly. Children live in the vector at +0x160/+0x168; +0x178 is the parent; +0x1e0 the running flag.
// Virtual slots: +0x248 setParent, +0x268 removeFromParentAndCleanup, +0x270 removeChild, +0x320 onExit,
// +0x328 onExitTransitionDidStart, +0x330 cleanup.

namespace {

constexpr unsigned long kRefRelease = 0x74f474UL;

unsigned char *bytes(void *p) { return static_cast<unsigned char *>(p); }

void *vslot(void *obj, unsigned long off) {
    return bytes(*reinterpret_cast<void **>(obj)) + off;
}

void node_detach_child(void *self, void *child, long index, bool cleanup) {
    if (bytes(self)[0x1e0] != 0) {
        lift_icall(vslot(child, 0x328), child);
        lift_icall(vslot(child, 0x320), child);
    }
    if (cleanup) {
        lift_icall(vslot(child, 0x330), child);
    }
    lift_icall(vslot(child, 0x248), child, static_cast<void *>(nullptr));

    void **begin = *reinterpret_cast<void ***>(bytes(self) + 0x160);
    void **end = *reinterpret_cast<void ***>(bytes(self) + 0x168);
    void **slot = begin + index;
    lift_fcall(kRefRelease, *slot);
    const long remaining = end - (slot + 1);
    if (remaining > 0) {
        std::memmove(slot, slot + 1, static_cast<std::size_t>(remaining) * sizeof(void *));
    }
    *reinterpret_cast<void ***>(bytes(self) + 0x168) = slot + remaining;
}

void node_remove_child(void *self, void *child, bool cleanup) {
    void **begin = *reinterpret_cast<void ***>(bytes(self) + 0x160);
    void **end = *reinterpret_cast<void ***>(bytes(self) + 0x168);
    if (begin == end) {
        return;
    }
    for (void **it = begin; it != end; ++it) {
        if (*it == child) {
            node_detach_child(self, child, it - begin, cleanup);
            return;
        }
    }
}

void node_remove_from_parent_and_cleanup(void *self, bool cleanup) {
    void *parent = *reinterpret_cast<void **>(bytes(self) + 0x178);
    if (parent != nullptr) {
        lift_icall(vslot(parent, 0x270), parent, self, cleanup);
    }
}

void node_remove_from_parent(void *self) {
    lift_icall(vslot(self, 0x268), self, true);
}

lift_fn_register lift_reg_node_remove_child(0x700b8cUL, reinterpret_cast<void *>(&node_remove_child));
lift_fn_register lift_reg_node_detach_child(0x700c04UL, reinterpret_cast<void *>(&node_detach_child));
lift_fn_register lift_reg_node_remove_from_parent(0x700b58UL, reinterpret_cast<void *>(&node_remove_from_parent));
lift_fn_register lift_reg_node_remove_from_parent_and_cleanup(0x700b68UL,
                                                              reinterpret_cast<void *>(&node_remove_from_parent_and_cleanup));

}  // namespace
