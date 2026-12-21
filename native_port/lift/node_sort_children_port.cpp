#include <algorithm>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Node::sortAllChildren() (Ghidra 0x800e70, vaddr 0x700e70). Re-sorts the children vector at
// +0x160..+0x168 by (local z-order, order of arrival) when the dirty flag at +0x1e3 is set.
void cocos2d_Node_sortAllChildren(void *self) {
    unsigned char *s = static_cast<unsigned char *>(self);
    if (s[0x1e3] == 0) {
        return;
    }
    void **begin = *reinterpret_cast<void ***>(s + 0x160);
    void **end = *reinterpret_cast<void ***>(s + 0x168);
    // sortNodes' comparator (0x70ea98) compares the signed 64-bit _localZOrderAndArrival at +0x150: local z-order in
    // the high word, order of arrival in the low word. Comparing only the z-order let equal-z children come out in
    // any order: in battle the PS1 framebuffer sprite (z 0) was drawn over the z-0 battle UI added before it.
    std::sort(begin, end, [](void *a, void *b) {
        std::int64_t ka, kb;
        std::memcpy(&ka, static_cast<unsigned char *>(a) + 0x150, sizeof ka);
        std::memcpy(&kb, static_cast<unsigned char *>(b) + 0x150, sizeof kb);
        return ka < kb;
    });
    s[0x1e3] = 0;
}

static lift_fn_register lift_reg_node_sort_all_children(0x700e70UL,
                                                        reinterpret_cast<void *>(&cocos2d_Node_sortAllChildren));

// Hand port of cocos2d::Node::reorderChild(Node *, int) (vaddr 0x700e30). Marks this node's children dirty, stamps
// the child with the next global order-of-arrival (the int behind the GOT slot 0xac0b18, s_globalOrderOfArrival;
// the child's +0x150 word, keeping its +0x154 half), then tail-calls the child's virtual setLocalZOrder (slot +0x28).
void cocos2d_Node_reorderChild(void *self, void *child, int zOrder) {
    unsigned char *s = static_cast<unsigned char *>(self);
    unsigned char *c = static_cast<unsigned char *>(child);
    s[0x1e3] = 1;
    auto *counter = reinterpret_cast<int *>(lift_load(&LIFT_DATA_AT(0xac0b18), 0, 8));
    const int arrival = ++*counter;
    std::memcpy(c + 0x150, &arrival, sizeof arrival);
    void *vtable = *reinterpret_cast<void **>(c);
    lift_icall(static_cast<unsigned char *>(vtable) + 0x28, child, zOrder);
}

static lift_fn_register lift_reg_node_reorder_child(0x700e30UL, reinterpret_cast<void *>(&cocos2d_Node_reorderChild));
