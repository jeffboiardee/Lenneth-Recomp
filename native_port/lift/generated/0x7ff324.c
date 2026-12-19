#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPositionZ @ 0x7ff324

/* cocos2d_Node_getPositionZ() const */

undefined4 __thiscall cocos2d_Node_getPositionZ(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x40);
}


static lift_fn_register lift_reg_cocos2d_Node_getPositionZ(0x6ff324UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getPositionZ));
