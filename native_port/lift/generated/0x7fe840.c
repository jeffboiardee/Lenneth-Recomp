#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSkewY @ 0x7fe840

/* cocos2d_Node_setSkewY(float) */

void __thiscall cocos2d_Node_setSkewY(Node *self,float param_1)

{
  if (*(float *)(((unsigned char *)self) + 0x54) == param_1) {
    return;
  }
  *(float *)(((unsigned char *)self) + 0x54) = param_1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setSkewY(0x6fe840UL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setSkewY));
