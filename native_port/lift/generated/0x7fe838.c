#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getSkewY @ 0x7fe838

/* cocos2d_Node_getSkewY() const */

undefined4 __thiscall cocos2d_Node_getSkewY(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x54);
}


static lift_fn_register lift_reg_cocos2d_Node_getSkewY(0x6fe838UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getSkewY));
