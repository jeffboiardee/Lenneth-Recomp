#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unschedule @ 0x8019ec

/* cocos2d_Node_unschedule(void (cocos2d::Ref::*)(float)) */

void __thiscall cocos2d_Node_unschedule(Node *self,_func_void_float *param_1)

{
  ulong in_x2;
  
  if ((param_1 == (_func_void_float *)0x0) && (in_x2 == 0 || (in_x2 & 1) == 0)) {
    return;
  }
  cocos2d_Scheduler_unschedule(*(_func_void_float **)(((unsigned char *)self) + 0x1c8),(Ref *)param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_unschedule(0x7019ecUL, (void *)static_cast<void (*)(Node *, _func_void_float *)>(&cocos2d_Node_unschedule));
