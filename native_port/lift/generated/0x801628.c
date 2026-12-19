#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isScheduled @ 0x801628

/* cocos2d_Node_isScheduled(lift_string const&) */

void __thiscall cocos2d_Node_isScheduled__0x801628(Node *self,void *param_1)

{
  cocos2d_Scheduler_isScheduled(*(Scheduler **)(((unsigned char *)self) + 0x1c8),param_1,self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_isScheduled(0x701628UL, (void *)static_cast<void (*)(Node *, void *)>(&cocos2d_Node_isScheduled__0x801628));
