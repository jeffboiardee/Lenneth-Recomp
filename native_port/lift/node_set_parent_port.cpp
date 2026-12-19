#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Node::setParent(Node*), Ghidra 0x7ff4d8 (vaddr 0x6ff4d8). Stores the parent at +0x178 and sets the
// flag bytes at +0x138, +0xf4 and +0x149 to 1 (verified from the disassembly of libMyGame.so).
namespace {

void cocos2d_Node_setParent(Node *self, Node *parent) {
    unsigned char *node = reinterpret_cast<unsigned char *>(self);
    *reinterpret_cast<Node **>(node + 0x178) = parent;
    node[0x138] = 1;
    node[0xf4] = 1;
    node[0x149] = 1;
}

static lift_fn_register lift_reg_node_set_parent(0x6ff4d8UL, reinterpret_cast<void *>(&cocos2d_Node_setParent));

}  // namespace
