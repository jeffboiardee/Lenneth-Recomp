#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Node::getLocalZOrder() const, Ghidra 0x3e1294 (vaddr 0x2e1294). Reads the int at +0x158.
// Node::_setLocalZOrder(int), Ghidra 0x7fe8e0 (vaddr 0x6fe8e0). Writes the int to +0x154 and +0x158.
namespace {

int cocos2d_Node_getLocalZOrder(const Node *self) {
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(self) + 0x158);
}

void cocos2d_Node_setLocalZOrder(Node *self, int zOrder) {
    unsigned char *node = reinterpret_cast<unsigned char *>(self);
    *reinterpret_cast<int *>(node + 0x154) = zOrder;
    *reinterpret_cast<int *>(node + 0x158) = zOrder;
}

static lift_fn_register lift_reg_node_get_local_z_order(0x2e1294UL, reinterpret_cast<void *>(&cocos2d_Node_getLocalZOrder));
static lift_fn_register lift_reg_node_set_local_z_order(0x6fe8e0UL, reinterpret_cast<void *>(&cocos2d_Node_setLocalZOrder));

}  // namespace
