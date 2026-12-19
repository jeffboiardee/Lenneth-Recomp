#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of Node::onExit() (Ghidra 0x801420) and ComponentContainer::onExit() (Ghidra 0x8bff30).
// Node::onExit calls vfunc +0x30 on the object at +0x250, ComponentContainer::onExit when the container at +0x1e8 is
// non-empty, then vfunc +0x3c0 on itself, and vfunc +0x320 on each child.

namespace {

void *vtable_entry(const void *obj, std::uintptr_t off) {
    return reinterpret_cast<void *>(*reinterpret_cast<const std::uintptr_t *>(obj) + off);
}

void cocos2d_ComponentContainer_onExit(unsigned char *container) {
    void **entry = *reinterpret_cast<void ***>(container + 0x10);
    while (entry != nullptr) {
        void *component = entry[5];
        lift_icall(vtable_entry(component, 0x48), component);
        entry = reinterpret_cast<void **>(*entry);
    }
}

void cocos2d_Node_onExit(Node *self) {
    unsigned char *node = reinterpret_cast<unsigned char *>(self);

    void *handler = *reinterpret_cast<void **>(node + 0x250);
    if (handler != nullptr) {
        lift_icall(vtable_entry(handler, 0x30), handler);
    }

    unsigned char *container = *reinterpret_cast<unsigned char **>(node + 0x1e8);
    if (container != nullptr && *reinterpret_cast<void **>(container + 0x18) != nullptr) {
        cocos2d_ComponentContainer_onExit(container);
    }

    lift_icall(vtable_entry(node, 0x3c0), node);

    Node **children = *reinterpret_cast<Node ***>(node + 0x160);
    Node **childrenEnd = *reinterpret_cast<Node ***>(node + 0x168);
    node[0x1e0] = 0;
    for (; children != childrenEnd; ++children) {
        lift_icall(vtable_entry(*children, 0x320), *children);
    }
}

static lift_fn_register lift_reg_node_on_exit(0x701420UL, reinterpret_cast<void *>(&cocos2d_Node_onExit));
static lift_fn_register lift_reg_component_container_on_exit(0x7bff30UL,
                                                             reinterpret_cast<void *>(&cocos2d_ComponentContainer_onExit));

}  // namespace
