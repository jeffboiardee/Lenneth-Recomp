#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScaleY @ 0x7ff1d4

/* cocos2d_Node_getScaleY() const */

undefined4 __thiscall cocos2d_Node_getScaleY(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x30);
}


static lift_fn_register lift_reg_cocos2d_Node_getScaleY(0x6ff1d4UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getScaleY));
