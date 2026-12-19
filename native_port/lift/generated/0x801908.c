#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// schedule @ 0x801908

/* cocos2d_Node_schedule(void (cocos2d::Ref::*)(float), float, unsigned int, float) */

void __thiscall
cocos2d_Node_schedule(Node *self,_func_void_float *param_1,float param_2,uint param_3,float param_4)

{
  bool in_w3;
  
  cocos2d_Scheduler_schedule(*(Scheduler **)(((unsigned char *)self) + 0x1c8),param_1,(Ref *)(ulong)param_3,param_2,(uint)self
                      ,param_4,in_w3);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_schedule(0x701908UL, (void *)static_cast<void (*)(Node *, _func_void_float *, float, uint, float)>(&cocos2d_Node_schedule));
