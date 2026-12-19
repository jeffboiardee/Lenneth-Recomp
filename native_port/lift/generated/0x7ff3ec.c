#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getAnchorPointInPoints @ 0x7ff3ec

/* cocos2d_Node_getAnchorPointInPoints() const */

Node * __thiscall cocos2d_Node_getAnchorPointInPoints(Node *self)

{
  return (Node *)(((unsigned char *)self) + 0x58);
}


static lift_fn_register lift_reg_cocos2d_Node_getAnchorPointInPoints(0x6ff3ecUL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getAnchorPointInPoints));
