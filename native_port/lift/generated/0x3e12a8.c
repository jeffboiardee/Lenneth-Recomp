#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGlobalZOrder @ 0x3e12a8

/* cocos2d_Node_getGlobalZOrder() const */

undefined4 __thiscall cocos2d_Node_getGlobalZOrder(Node *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x15c);
}


static lift_fn_register lift_reg_cocos2d_Node_getGlobalZOrder(0x2e12a8UL, (void *)static_cast<undefined4 (*)(Node *)>(&cocos2d_Node_getGlobalZOrder));
