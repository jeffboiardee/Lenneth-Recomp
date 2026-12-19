#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleAllCallbacks @ 0x7fe768

/* cocos2d_Node_unscheduleAllCallbacks() */

void __thiscall cocos2d_Node_unscheduleAllCallbacks(Node *self)

{
  cocos2d_Scheduler_unscheduleAllForTarget(*(Scheduler **)(((unsigned char *)self) + 0x1c8),self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_unscheduleAllCallbacks(0x6fe768UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_unscheduleAllCallbacks));
