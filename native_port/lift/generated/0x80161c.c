#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isScheduled @ 0x80161c

/* cocos2d_Node_isScheduled(void (cocos2d::Ref::*)(float)) */

void __thiscall cocos2d_Node_isScheduled(Node *self,_func_void_float *param_1)

{
  cocos2d_Scheduler_isScheduled(*(_func_void_float **)(((unsigned char *)self) + 0x1c8),(Ref *)param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_isScheduled(0x70161cUL, (void *)static_cast<void (*)(Node *, _func_void_float *)>(&cocos2d_Node_isScheduled));
