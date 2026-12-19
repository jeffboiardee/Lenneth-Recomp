#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getActionByTag @ 0x8015b4

/* cocos2d_Node_getActionByTag(int) */

void __thiscall cocos2d_Node_getActionByTag(Node *self,int param_1)

{
  cocos2d_ActionManager_getActionByTag(*(ActionManager **)(((unsigned char *)self) + 0x1d0),param_1,self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getActionByTag(0x7015b4UL, (void *)static_cast<void (*)(Node *, int)>(&cocos2d_Node_getActionByTag));
