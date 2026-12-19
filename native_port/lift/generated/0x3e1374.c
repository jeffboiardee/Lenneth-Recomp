#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScheduler @ 0x3e1374

/* cocos2d_Node_getScheduler() const */

undefined8 __thiscall cocos2d_Node_getScheduler__0x3e1374(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1c8);
}


static lift_fn_register lift_reg_cocos2d_Node_getScheduler(0x2e1374UL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getScheduler__0x3e1374));
