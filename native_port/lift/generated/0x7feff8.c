#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRotationSkewY @ 0x7feff8

/* cocos2d_Node_getRotationSkewY() const */

undefined4 __thiscall cocos2d_Node_getRotationSkewY(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x18);
}


static lift_fn_register lift_reg_cocos2d_Node_getRotationSkewY(0x6feff8UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getRotationSkewY));
