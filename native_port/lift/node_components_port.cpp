#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Node::removeAllComponents() (ELF 0x702b3c), reached through the vtable slot 0x468 from
// Node D2. ComponentContainer::removeAll (ELF 0x7bfd9c) is not ported. A null container (+0x1e8) returns
// immediately, and a non-null one is reached through lift_fcall, which aborts at that address until it is ported.

// cocos2d::Node::removeAllComponents(), ELF 0x702b3c.
void cocos2d_Node_removeAllComponents(void *self) {
    void *components = *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + 0x1e8);
    if (components == nullptr) {
        return;
    }
    lift_fcall(0x7bfd9cUL, components);
}

// Hand port of cocos2d::Node::update(float) (ELF 0x701ac4). The component container (+0x1e8) is visited only
// when it is non-null and its +0x18 field is non-zero. ComponentContainer::visit (ELF 0x7bfe80) is reached through
// lift_fcall, so it aborts at that address until it is ported.
void cocos2d_Node_update(void *self, float dt) {
    void *components = *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + 0x1e8);
    if (components == nullptr || *reinterpret_cast<unsigned long *>(static_cast<unsigned char *>(components) + 0x18) == 0) {
        return;
    }
    lift_fcall(0x7bfe80UL, components, dt);
}

static lift_fn_register lift_reg_node_remove_all_components(
    0x702b3cUL, reinterpret_cast<void *>(&cocos2d_Node_removeAllComponents));
static lift_fn_register lift_reg_node_update(0x701ac4UL, reinterpret_cast<void *>(&cocos2d_Node_update));
