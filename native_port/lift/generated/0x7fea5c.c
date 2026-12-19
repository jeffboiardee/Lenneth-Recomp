#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateRotationQuat @ 0x7fea5c

/* cocos2d_Node_updateRotationQuat() */

void __thiscall cocos2d_Node_updateRotationQuat(Node *self)

{
  float __x;
  float fVar1;
  float local_58;
  float fStack_54;
  float local_50;
  float fStack_4c;
  float local_48;
  float fStack_44;
  
  fVar1 = *(float *)(((unsigned char *)self) + 0x10);
  __x = *(float *)(((unsigned char *)self) + 0x14) * 0.5 * -0.017453292;
  if (*(float *)(((unsigned char *)self) + 0x14) != *(float *)(((unsigned char *)self) + 0x18)) {
    __x = 0.0;
  }
  sincosf(*(float *)(((unsigned char *)self) + 0xc) * 0.5 * 0.017453292,&fStack_4c,&local_50);
  sincosf(fVar1 * 0.5 * 0.017453292,&fStack_44,&local_48);
  sincosf(__x,&fStack_54,&local_58);
  *(float *)(((unsigned char *)self) + 0x1c) = fStack_4c * local_48 * local_58 - local_50 * fStack_44 * fStack_54;
  *(float *)(((unsigned char *)self) + 0x20) = local_50 * fStack_44 * local_58 + fStack_4c * local_48 * fStack_54;
  *(float *)(((unsigned char *)self) + 0x24) = local_50 * local_48 * fStack_54 - fStack_4c * fStack_44 * local_58;
  *(float *)(((unsigned char *)self) + 0x28) = local_50 * local_48 * local_58 + fStack_4c * fStack_44 * fStack_54;
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_updateRotationQuat(0x6fea5cUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_updateRotationQuat));
