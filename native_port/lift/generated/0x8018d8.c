#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unscheduleUpdate @ 0x8018d8

/* cocos2d_Node_unscheduleUpdate() */

void __thiscall cocos2d_Node_unscheduleUpdate(Node *self)

{
  Scheduler_unscheduleUpdate(*(Scheduler **)(((unsigned char *)self) + 0x1c8),self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_unscheduleUpdate(0x7018d8UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_unscheduleUpdate));
