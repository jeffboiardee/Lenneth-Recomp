#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Node::isVisible() const (Ghidra 0x7ff3b8, vaddr 0x6ff3b8). Returns the visibility byte at +0x1e1.
static unsigned char cocos2d_Node_isVisible(void *self) {
    return static_cast<unsigned char *>(self)[0x1e1];
}

static lift_fn_register lift_reg_node_is_visible(0x6ff3b8UL, reinterpret_cast<void *>(&cocos2d_Node_isVisible));
