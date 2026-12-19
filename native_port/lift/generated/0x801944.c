#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// schedule @ 0x801944

/* cocos2d_Node_schedule(std::function<void (float)> const&,
   lift_string
   const&) */

void __thiscall cocos2d_Node_schedule(Node *self,function *param_1,void *param_2)

{
  cocos2d_Scheduler_schedule(*(Scheduler **)(((unsigned char *)self) + 0x1c8),param_1,self,0.0,((unsigned char *)self)[0x1e0] == (unsigned char)0x0,
                      param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_schedule(0x701944UL, (void *)static_cast<void (*)(Node *, function *, void *)>(&cocos2d_Node_schedule));
