#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// operator= @ 0x40c8a4

/* ss_SsEffectBehavior_TEMPNAMEPLACEHOLDERVALUE(ss::SsEffectBehavior const&) */

SsEffectBehavior * __thiscall
ss::SsEffectBehavior::operator=(SsEffectBehavior *self,SsEffectBehavior *param_1)

{
  ulong uVar1;
  SsEffectBehavior *pSVar2;
  undefined8 uVar3;
  
  if (self != param_1) {
    lift_vector_assign_ptr((void *)
               (((unsigned char *)self) + 8),*(SsEffectElementBase ***)(((unsigned char *)param_1) + 8),
               *(SsEffectElementBase ***)(((unsigned char *)param_1) + 0x10));
  }
  *(undefined4 *)(((unsigned char *)self) + 0x20) = *(undefined4 *)(((unsigned char *)param_1) + 0x20);
  uVar3 = *(undefined8 *)(((unsigned char *)param_1) + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = *(undefined8 *)(((unsigned char *)param_1) + 0x30);
  *(undefined8 *)(((unsigned char *)self) + 0x28) = uVar3;
  cocos2d_Rect_assign((Rect *)(((unsigned char *)self) + 0x38),(Rect *)(((unsigned char *)param_1) + 0x38));
  if (self != param_1) {
    uVar1 = *(ulong *)(((unsigned char *)param_1) + 0x50);
    pSVar2 = (SsEffectBehavior *)(*(SsEffectBehavior **)(((unsigned char *)param_1) + 0x58));
    if (((byte)((unsigned char *)param_1)[0x48] & 1) == 0) {
      pSVar2 = (SsEffectBehavior *)(((unsigned char *)param_1) + 0x49);
      uVar1 = (ulong)((byte)((unsigned char *)param_1)[0x48] >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x48),(char *)pSVar2,uVar1);
    *(undefined4 *)(((unsigned char *)self) + 0x60) = *(undefined4 *)(((unsigned char *)param_1) + 0x60);
    uVar1 = (ulong)((byte)((unsigned char *)param_1)[0x68] >> 1);
    pSVar2 = (SsEffectBehavior *)(((unsigned char *)param_1) + 0x69);
    if (((byte)((unsigned char *)param_1)[0x68] & 1) != 0) {
      uVar1 = *(ulong *)(((unsigned char *)param_1) + 0x70);
      pSVar2 = (SsEffectBehavior *)(*(SsEffectBehavior **)(((unsigned char *)param_1) + 0x78));
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x68),(char *)pSVar2,uVar1);
    uVar1 = (ulong)((byte)((unsigned char *)param_1)[0x80] >> 1);
    pSVar2 = (SsEffectBehavior *)(((unsigned char *)param_1) + 0x81);
    if (((byte)((unsigned char *)param_1)[0x80] & 1) != 0) {
      uVar1 = *(ulong *)(((unsigned char *)param_1) + 0x88);
      pSVar2 = (SsEffectBehavior *)(*(SsEffectBehavior **)(((unsigned char *)param_1) + 0x90));
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x80),(char *)pSVar2,uVar1);
    uVar1 = (ulong)((byte)((unsigned char *)param_1)[0x98] >> 1);
    pSVar2 = (SsEffectBehavior *)(((unsigned char *)param_1) + 0x99);
    if (((byte)((unsigned char *)param_1)[0x98] & 1) != 0) {
      uVar1 = *(ulong *)(((unsigned char *)param_1) + 0xa0);
      pSVar2 = (SsEffectBehavior *)(*(SsEffectBehavior **)(((unsigned char *)param_1) + 0xa8));
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x98),(char *)pSVar2,uVar1);
  }
  *(undefined4 *)(((unsigned char *)self) + 0xb0) = *(undefined4 *)(((unsigned char *)param_1) + 0xb0);
  return self;
}


