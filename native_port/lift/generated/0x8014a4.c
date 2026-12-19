#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setEventDispatcher @ 0x8014a4

/* cocos2d_Node_setEventDispatcher(cocos2d::EventDispatcher*) */

void __thiscall cocos2d_Node_setEventDispatcher(Node *self,EventDispatcher *param_1)

{
  if (*(EventDispatcher **)(((unsigned char *)self) + 0x1d8) != param_1) {
    cocos2d_EventDispatcher_removeEventListenersForTarget(*(EventDispatcher **)(((unsigned char *)self) + 0x1d8),self,false);
    if (param_1 != (EventDispatcher *)0x0) {
      cocos2d_Ref_retain((Ref *)param_1);
    }
    if (*(Ref **)(((unsigned char *)self) + 0x1d8) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x1d8));
    }
    *(EventDispatcher **)(((unsigned char *)self) + 0x1d8) = param_1;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setEventDispatcher(0x7014a4UL, (void *)static_cast<void (*)(Node *, EventDispatcher *)>(&cocos2d_Node_setEventDispatcher));
