#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stopAllActions @ 0x7fe75c

/* cocos2d_Node_stopAllActions() */

void __thiscall cocos2d_Node_stopAllActions(Node *self)

{
  cocos2d_ActionManager_removeAllActionsFromTarget(*(ActionManager **)(((unsigned char *)self) + 0x1d0),self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_stopAllActions(0x6fe75cUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_stopAllActions));
