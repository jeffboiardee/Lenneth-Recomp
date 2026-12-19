#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScaleX @ 0x7ff170

/* cocos2d_Node_getScaleX() const */

undefined4 __thiscall cocos2d_Node_getScaleX(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x2c);
}


static lift_fn_register lift_reg_cocos2d_Node_getScaleX(0x6ff170UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getScaleX));
