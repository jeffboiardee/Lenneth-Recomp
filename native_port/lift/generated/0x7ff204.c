#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScaleZ @ 0x7ff204

/* cocos2d_Node_getScaleZ() const */

undefined4 __thiscall cocos2d_Node_getScaleZ(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x34);
}


static lift_fn_register lift_reg_cocos2d_Node_getScaleZ(0x6ff204UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getScaleZ));
