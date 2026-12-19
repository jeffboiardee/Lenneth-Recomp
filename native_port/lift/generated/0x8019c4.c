#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// scheduleOnce @ 0x8019c4

/* cocos2d_Node_scheduleOnce(std::function<void (float)> const&, float,
   lift_string
   const&) */

void __thiscall
cocos2d_Node_scheduleOnce(Node *self,function *param_1,float param_2,void *param_3)

{
  cocos2d_Scheduler_schedule(*(Scheduler **)(((unsigned char *)self) + 0x1c8),param_1,self,0.0,0,param_2,
                      ((unsigned char *)self)[0x1e0] == (unsigned char)0x0,param_3);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_scheduleOnce(0x7019c4UL, (void *)static_cast<void (*)(Node *, function *, float, void *)>(&cocos2d_Node_scheduleOnce));
