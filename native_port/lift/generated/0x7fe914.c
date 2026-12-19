#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setGlobalZOrder @ 0x7fe914

/* cocos2d_Node_setGlobalZOrder(float) */

void __thiscall cocos2d_Node_setGlobalZOrder(Node *self,float param_1)

{
  if (*(float *)(((unsigned char *)self) + 0x15c) == param_1) {
    return;
  }
  *(float *)(((unsigned char *)self) + 0x15c) = param_1;
  EventDispatcher_setDirtyForNode(*(EventDispatcher **)(((unsigned char *)self) + 0x1d8),self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setGlobalZOrder(0x6fe914UL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setGlobalZOrder));
