#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChildrenCount @ 0x7ff3a8

/* cocos2d_Node_getChildrenCount() const */

long __thiscall cocos2d_Node_getChildrenCount(Node *self)

{
  return *(long *)(((unsigned char *)self) + 0x168) - *(long *)(((unsigned char *)self) + 0x160) >> 3;
}


static lift_fn_register lift_reg_cocos2d_Node_getChildrenCount(0x6ff3a8UL, (void *)static_cast<long (*)(Node *)>(&cocos2d_Node_getChildrenCount));
