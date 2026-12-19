#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// scheduleOnce @ 0x8019a0

/* cocos2d_Node_scheduleOnce(void (cocos2d::Ref::*)(float), float) */

void cocos2d_Node_scheduleOnce(_func_void_float *param_1,float param_2)

{
  _func_void_float *in_x1;
  Ref *in_x2;
  
  cocos2d_Scheduler_schedule(*(Scheduler **)(((unsigned char *)param_1) + 0x1c8),in_x1,in_x2,0.0,(uint)param_1,param_2,false);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_scheduleOnce(0x7019a0UL, (void *)static_cast<void (*)(_func_void_float *, float)>(&cocos2d_Node_scheduleOnce));
