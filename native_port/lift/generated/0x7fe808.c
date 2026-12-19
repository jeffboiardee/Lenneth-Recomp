#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSkewX @ 0x7fe808

/* cocos2d_Node_getSkewX() const */

undefined4 __thiscall cocos2d_Node_getSkewX(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x50);
}


static lift_fn_register lift_reg_cocos2d_Node_getSkewX(0x6fe808UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getSkewX));
