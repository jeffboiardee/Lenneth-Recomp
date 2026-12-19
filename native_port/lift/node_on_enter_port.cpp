#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Node::onEnter(), Ghidra 0x7012dc (vaddr 0x7012dc). Verified from the disassembly of libMyGame.so.
namespace {

std::uintptr_t vptr_of(const void *obj) {
    return *reinterpret_cast<const std::uintptr_t *>(obj);
}

void *vtable_entry(const void *obj, std::uintptr_t off) {
    return reinterpret_cast<void *>(vptr_of(obj) + off);
}

void cocos2d_Node_onEnter(Node *self) {
    unsigned char *node = reinterpret_cast<unsigned char *>(self);

    void *handler = *reinterpret_cast<void **>(node + 0x220);
    if (handler != nullptr) {
        lift_icall(vtable_entry(handler, 0x30), handler);
    }

    void *container = *reinterpret_cast<void **>(node + 0x1e8);
    if (container != nullptr && *reinterpret_cast<void **>(static_cast<unsigned char *>(container) + 0x18) != nullptr) {
        std::fprintf(stderr, "lift: Node::onEnter with components (ComponentContainer::onEnter not ported)\n");
        std::abort();
    }

    node[0x1e4] = 0;
    Node **children = *reinterpret_cast<Node ***>(node + 0x160);
    Node **childrenEnd = *reinterpret_cast<Node ***>(node + 0x168);
    for (; children != childrenEnd; ++children) {
        lift_icall(vtable_entry(*children, 0x310), *children);
    }

    lift_icall(vtable_entry(self, 0x3b8), self);
    node[0x1e0] = 1;
}

static lift_fn_register lift_reg_node_on_enter(0x7012dcUL, reinterpret_cast<void *>(&cocos2d_Node_onEnter));

}  // namespace
