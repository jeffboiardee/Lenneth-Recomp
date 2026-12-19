#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setRotationSkewY @ 0x7ff000

/* cocos2d_Node_setRotationSkewY(float) */

void __thiscall cocos2d_Node_setRotationSkewY(Node *self,float param_1)

{
  float __x;
  float fVar1;
  float local_58;
  float fStack_54;
  float local_50;
  float fStack_4c;
  float local_48;
  float fStack_44;
  
  if (*(float *)(((unsigned char *)self) + 0x18) != param_1) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x138) = 0x1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0xf4) = 0x1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x149) = 0x1;
    fVar1 = *(float *)(((unsigned char *)self) + 0x10);
    *(float *)(((unsigned char *)self) + 0x18) = param_1;
    __x = *(float *)(((unsigned char *)self) + 0x14) * 0.5 * -0.017453292;
    if (*(float *)(((unsigned char *)self) + 0x14) != param_1) {
      __x = 0.0;
    }
    sincosf(*(float *)(((unsigned char *)self) + 0xc) * 0.5 * 0.017453292,&fStack_4c,&local_50);
    sincosf(fVar1 * 0.5 * 0.017453292,&fStack_44,&local_48);
    sincosf(__x,&fStack_54,&local_58);
    *(float *)(((unsigned char *)self) + 0x1c) = fStack_4c * local_48 * local_58 - local_50 * fStack_44 * fStack_54;
    *(float *)(((unsigned char *)self) + 0x20) = local_50 * fStack_44 * local_58 + fStack_4c * local_48 * fStack_54;
    *(float *)(((unsigned char *)self) + 0x24) = local_50 * local_48 * fStack_54 - fStack_4c * fStack_44 * local_58;
    *(float *)(((unsigned char *)self) + 0x28) = local_50 * local_48 * local_58 + fStack_4c * fStack_44 * fStack_54;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_setRotationSkewY(0x6ff000UL, (void *)static_cast<void (*)(Node *, float)>(&cocos2d_Node_setRotationSkewY));
