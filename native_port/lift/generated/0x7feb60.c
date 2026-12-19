#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRotationSkewX @ 0x7feb60

/* cocos2d_Node_getRotationSkewX() const */

undefined4 __thiscall cocos2d_Node_getRotationSkewX(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x14);
}


static lift_fn_register lift_reg_cocos2d_Node_getRotationSkewX(0x6feb60UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getRotationSkewX));
