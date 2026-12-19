#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stopActionByTag @ 0x801588

/* cocos2d_Node_stopActionByTag(int) */

void __thiscall cocos2d_Node_stopActionByTag(Node *self,int param_1)

{
  cocos2d_ActionManager_removeActionByTag(*(ActionManager **)(((unsigned char *)self) + 0x1d0),param_1,self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_stopActionByTag(0x701588UL, (void *)static_cast<void (*)(Node *, int)>(&cocos2d_Node_stopActionByTag));
