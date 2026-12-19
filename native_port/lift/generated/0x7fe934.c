#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getRotation @ 0x7fe934

/* cocos2d_Node_getRotation() const */

undefined4 __thiscall cocos2d_Node_getRotation(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x14);
}


static lift_fn_register lift_reg_cocos2d_Node_getRotation(0x6fe934UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getRotation));
