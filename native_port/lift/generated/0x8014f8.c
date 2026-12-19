#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setActionManager @ 0x8014f8

/* cocos2d_Node_setActionManager(cocos2d::ActionManager*) */

void __thiscall cocos2d_Node_setActionManager(Node *self,ActionManager *param_1)

{
  if (*(ActionManager **)(((unsigned char *)self) + 0x1d0) != param_1) {
    cocos2d_ActionManager_removeAllActionsFromTarget(*(ActionManager **)(((unsigned char *)self) + 0x1d0),self);
    if (param_1 != (ActionManager *)0x0) {
      cocos2d_Ref_retain((Ref *)param_1);
    }
    if (*(Ref **)(((unsigned char *)self) + 0x1d0) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x1d0));
    }
    *(ActionManager **)(((unsigned char *)self) + 0x1d0) = param_1;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setActionManager(0x7014f8UL, (void *)static_cast<void (*)(Node *, ActionManager *)>(&cocos2d_Node_setActionManager));
