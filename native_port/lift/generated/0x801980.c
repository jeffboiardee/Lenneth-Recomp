#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// schedule @ 0x801980

/* cocos2d_Node_schedule(std::function<void (float)> const&, float, unsigned int, float,
   lift_string
   const&) */

void __thiscall
cocos2d_Node_schedule(Node *self,function *param_1,float param_2,uint param_3,float param_4,
          void *param_5)

{
  cocos2d_Scheduler_schedule(*(Scheduler **)(((unsigned char *)self) + 0x1c8),param_1,self,param_2,param_3,param_4,
                      ((unsigned char *)self)[0x1e0] == (unsigned char)0x0,param_5);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_schedule(0x701980UL, (void *)static_cast<void (*)(Node *, function *, float, uint, float, void *)>(&cocos2d_Node_schedule));
