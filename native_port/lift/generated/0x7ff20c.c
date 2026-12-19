#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScaleY @ 0x7ff20c

/* cocos2d_Node_setScaleY(float) */

void __thiscall cocos2d_Node_setScaleY(Node *self,float param_1)

{
  if (*(float *)(((unsigned char *)self) + 0x30) == param_1) {
    return;
  }
  *(float *)(((unsigned char *)self) + 0x30) = param_1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setScaleY(0x6ff20cUL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setScaleY));
