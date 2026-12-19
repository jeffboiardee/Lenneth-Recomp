#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// schedule @ 0x8018e4

/* cocos2d_Node_schedule(void (cocos2d::Ref::*)(float)) */

void cocos2d_Node_schedule(_func_void_float *param_1)

{
  _func_void_float *in_x1;
  Ref *in_x2;
  
  cocos2d_Scheduler_schedule(*(Scheduler **)(((unsigned char *)param_1) + 0x1c8),in_x1,in_x2,0.0,(uint)param_1,0.0,true);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_schedule(0x7018e4UL, (void *)static_cast<void (*)(_func_void_float *)>(&cocos2d_Node_schedule));
