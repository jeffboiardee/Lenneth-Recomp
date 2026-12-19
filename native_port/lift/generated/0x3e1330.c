#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getUserData @ 0x3e1330

/* cocos2d_Node_getUserData() const */

undefined8 __thiscall cocos2d_Node_getUserData__0x3e1330(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1b0);
}


static lift_fn_register lift_reg_cocos2d_Node_getUserData(0x2e1330UL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getUserData__0x3e1330));
