#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unschedule @ 0x801a20

/* cocos2d_Node_unschedule(lift_string const&) */

void __thiscall cocos2d_Node_unschedule__0x801a20(Node *self,void *param_1)

{
  cocos2d_Scheduler_unschedule(*(Scheduler **)(((unsigned char *)self) + 0x1c8),param_1,self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_unschedule(0x701a20UL, (void *)static_cast<void (*)(Node *, void *)>(&cocos2d_Node_unschedule__0x801a20));
