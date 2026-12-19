#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Node::onEnterTransitionDidFinish() (Ghidra 0x701368), verified against the disassembly.
// The object at +0x280 gets its vtable +0x30 call, and each child gets its vtable +0x318 call.

namespace {

void *vtable_entry(const void *obj, std::uintptr_t off) {
    return reinterpret_cast<void *>(*reinterpret_cast<const std::uintptr_t *>(obj) + off);
}

void cocos2d_Node_onEnterTransitionDidFinish(Node *self) {
    unsigned char *node = reinterpret_cast<unsigned char *>(self);

    void *handler = *reinterpret_cast<void **>(node + 0x280);
    if (handler != nullptr) {
        lift_icall(vtable_entry(handler, 0x30), handler);
    }

    node[0x1e4] = 1;
    Node **children = *reinterpret_cast<Node ***>(node + 0x160);
    Node **childrenEnd = *reinterpret_cast<Node ***>(node + 0x168);
    for (; children != childrenEnd; ++children) {
        lift_icall(vtable_entry(*children, 0x318), *children);
    }
}

static lift_fn_register lift_reg_node_on_enter_transition_did_finish(0x701368UL,
                                                                     reinterpret_cast<void *>(&cocos2d_Node_onEnterTransitionDidFinish));

}  // namespace
