#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getEventDispatcher @ 0x3e1354

/* cocos2d_Node_getEventDispatcher() const */

undefined8 __thiscall cocos2d_Node_getEventDispatcher(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1d8);
}


static lift_fn_register lift_reg_cocos2d_Node_getEventDispatcher(0x2e1354UL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getEventDispatcher));
