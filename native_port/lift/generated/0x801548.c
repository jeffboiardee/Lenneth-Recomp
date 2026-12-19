#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// runAction @ 0x801548

/* cocos2d_Node_runAction(cocos2d::Action*) */

Action * __thiscall cocos2d_Node_runAction(Node *self,Action *param_1)

{
  cocos2d_ActionManager_addAction(*(ActionManager **)(((unsigned char *)self) + 0x1d0),param_1,self,((unsigned char *)self)[0x1e0] == (unsigned char)0x0);
  return param_1;
}


static lift_fn_register lift_reg_cocos2d_Node_runAction(0x701548UL, (void *)static_cast<Action * (*)(Node *, Action *)>(&cocos2d_Node_runAction));
