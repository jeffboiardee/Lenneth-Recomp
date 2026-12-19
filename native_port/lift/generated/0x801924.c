#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// schedule @ 0x801924

/* cocos2d_Node_schedule(void (cocos2d::Ref::*)(float), float) */

void cocos2d_Node_schedule(_func_void_float *param_1,float param_2)

{
  _func_void_float *in_x1;
  Ref *in_x2;
  
  cocos2d_Scheduler_schedule(*(Scheduler **)(((unsigned char *)param_1) + 0x1c8),in_x1,in_x2,param_2,(uint)param_1,0.0,true);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_schedule(0x701924UL, (void *)static_cast<void (*)(_func_void_float *, float)>(&cocos2d_Node_schedule));
