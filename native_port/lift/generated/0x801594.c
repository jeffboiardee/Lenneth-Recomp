#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stopAllActionsByTag @ 0x801594

/* cocos2d_Node_stopAllActionsByTag(int) */

void __thiscall cocos2d_Node_stopAllActionsByTag(Node *self,int param_1)

{
  cocos2d_ActionManager_removeAllActionsByTag(*(ActionManager **)(((unsigned char *)self) + 0x1d0),param_1,self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_stopAllActionsByTag(0x701594UL, (void *)static_cast<void (*)(Node *, int)>(&cocos2d_Node_stopAllActionsByTag));
