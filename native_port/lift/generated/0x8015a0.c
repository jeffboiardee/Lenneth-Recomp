#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stopActionsByFlags @ 0x8015a0

/* cocos2d_Node_stopActionsByFlags(unsigned int) */

void __thiscall cocos2d_Node_stopActionsByFlags(Node *self,uint param_1)

{
  if (param_1 == 0) {
    return;
  }
  cocos2d_ActionManager_removeActionsByFlags(*(ActionManager **)(((unsigned char *)self) + 0x1d0),param_1,self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_stopActionsByFlags(0x7015a0UL, (void *)static_cast<void (*)(Node *, uint)>(&cocos2d_Node_stopActionsByFlags));
