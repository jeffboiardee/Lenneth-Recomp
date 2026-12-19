#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScheduler @ 0x8015cc

/* cocos2d_Node_setScheduler(cocos2d::Scheduler*) */

void __thiscall cocos2d_Node_setScheduler(Node *self,Scheduler *param_1)

{
  if (*(Scheduler **)(((unsigned char *)self) + 0x1c8) != param_1) {
    cocos2d_Scheduler_unscheduleAllForTarget(*(Scheduler **)(((unsigned char *)self) + 0x1c8),self);
    if (param_1 != (Scheduler *)0x0) {
      cocos2d_Ref_retain((Ref *)param_1);
    }
    if (*(Ref **)(((unsigned char *)self) + 0x1c8) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x1c8));
    }
    *(Scheduler **)(((unsigned char *)self) + 0x1c8) = param_1;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setScheduler(0x7015ccUL, (void *)static_cast<void (*)(Node *, Scheduler *)>(&cocos2d_Node_setScheduler));
