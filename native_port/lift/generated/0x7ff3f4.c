#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getAnchorPoint @ 0x7ff3f4

/* cocos2d_Node_getAnchorPoint() const */

Node * __thiscall cocos2d_Node_getAnchorPoint(Node *self)

{
  return (Node *)(((unsigned char *)self) + 0x60);
}


static lift_fn_register lift_reg_cocos2d_Node_getAnchorPoint(0x6ff3f4UL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getAnchorPoint));
