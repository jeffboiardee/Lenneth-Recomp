#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stopAction @ 0x801580

/* cocos2d_Node_stopAction(cocos2d::Action*) */

void __thiscall cocos2d_Node_stopAction(Node *self,Action *param_1)

{
  cocos2d_ActionManager_removeAction(*(ActionManager **)(((unsigned char *)self) + 0x1d0),param_1);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_stopAction(0x701580UL, (void *)static_cast<void (*)(Node *, Action *)>(&cocos2d_Node_stopAction));
