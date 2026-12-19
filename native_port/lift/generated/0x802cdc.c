#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getDisplayedColor @ 0x802cdc

/* cocos2d_Node_getDisplayedColor() const */

Node * __thiscall cocos2d_Node_getDisplayedColor(Node *self)

{
  return (Node *)(((unsigned char *)self) + 0x1f2);
}


static lift_fn_register lift_reg_cocos2d_Node_getDisplayedColor(0x702cdcUL, (void *)static_cast<Node * (*)(Node *)>(&cocos2d_Node_getDisplayedColor));
