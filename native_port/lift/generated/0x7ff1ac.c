#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setScaleX @ 0x7ff1ac

/* cocos2d_Node_setScaleX(float) */

void __thiscall cocos2d_Node_setScaleX(Node *self,float param_1)

{
  if (*(float *)(((unsigned char *)self) + 0x2c) == param_1) {
    return;
  }
  *(float *)(((unsigned char *)self) + 0x2c) = param_1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setScaleX(0x6ff1acUL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setScaleX));
