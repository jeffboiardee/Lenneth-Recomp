#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getScheduler @ 0x3e136c

/* cocos2d_Node_getScheduler() */

undefined8 __thiscall cocos2d_Node_getScheduler(Node *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x1c8);
}


static lift_fn_register lift_reg_cocos2d_Node_getScheduler(0x2e136cUL, (void *)static_cast<undefined8 (*)(Node *)>(&cocos2d_Node_getScheduler));
