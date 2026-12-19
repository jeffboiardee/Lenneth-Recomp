#include "native_port/lift/fn_table.h"

// Hand ports of cocos2d::Node::getParent() and getParent() const: both return the _parent pointer at +0x178 (vaddrs 0x2e1318 and 0x2e1320).
static void *cocos2d_Node_getParent(void *self) {
    return *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + 0x178);
}

static lift_fn_register lift_reg_node_get_parent(0x2e1318UL, reinterpret_cast<void *>(&cocos2d_Node_getParent));
static lift_fn_register lift_reg_node_get_parent_const(0x2e1320UL, reinterpret_cast<void *>(&cocos2d_Node_getParent));
