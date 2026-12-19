#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getActionManager @ 0x3e1364

/* cocos2d_Node_getActionManager() const */

undefined8 __thiscall cocos2d_Node_getActionManager__0x3e1364(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1d0);
}


static lift_fn_register lift_reg_cocos2d_Node_getActionManager(0x2e1364UL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getActionManager__0x3e1364));
