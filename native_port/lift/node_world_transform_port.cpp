#include "native_port/lift/engine_stubs.h"

// Hand port of cocos2d::Node::getNodeToWorldTransform() const (vaddr 0x702500). Dispatches through vtable slot +0x3e8 with a null parent; the Mat4 result comes back through the typed call's sret.
static Mat4 cocos2d_Node_getNodeToWorldTransform(void *self) {
    unsigned long vt = *reinterpret_cast<unsigned long *>(self);
    unsigned long target = *reinterpret_cast<unsigned long *>(vt + 0x3e8);
    using Fn = Mat4 (*)(void *, void *);
    return reinterpret_cast<Fn>(lift_resolve(target))(self, nullptr);
}

static lift_fn_register lift_reg_node_get_node_to_world(0x702500UL, reinterpret_cast<void *>(&cocos2d_Node_getNodeToWorldTransform));
