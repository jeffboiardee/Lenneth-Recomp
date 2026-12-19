#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNumberOfRunningActions @ 0x8015c0

/* cocos2d_Node_getNumberOfRunningActions() const */

void __thiscall cocos2d_Node_getNumberOfRunningActions(Node *self)

{
  cocos2d_ActionManager_getNumberOfRunningActionsInTarget(*(ActionManager **)(((unsigned char *)self) + 0x1d0),self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_getNumberOfRunningActions(0x7015c0UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_getNumberOfRunningActions));
