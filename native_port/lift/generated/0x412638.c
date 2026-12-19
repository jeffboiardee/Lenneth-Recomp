#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initEmitter @ 0x412638

/* ss_SsEffectRenderV2_initEmitter(SsEffectEmitter*, SsEffectNode*) */

void __thiscall
ss_SsEffectRenderV2_initEmitter(SsEffectRenderV2 *self,SsEffectEmitter *param_1,SsEffectNode *param_2)

{
  ulong uVar1;
  SsEffectNode *pSVar2;
  int iVar3;
  undefined8 uVar4;
  
  *(SsEffectNode **)(((unsigned char *)param_1) + 0x200) = (SsEffectNode *)(((unsigned char *)param_2) + 0x38);
  uVar4 = *(undefined8 *)(((unsigned char *)param_2) + 0x60);
  *(undefined8 *)(((unsigned char *)param_1) + 0x18) = *(undefined8 *)(((unsigned char *)param_2) + 0x68);
  *(undefined8 *)(((unsigned char *)param_1) + 0x10) = uVar4;
  cocos2d_Rect_assign((Rect *)(((unsigned char *)param_1) + 0x20),(Rect *)(((unsigned char *)param_2) + 0x70));
  if (((unsigned char *)param_1) + 0x10 == (unsigned char *)(((unsigned char *)param_2) + 0x60)) {
    *(undefined4 *)(((unsigned char *)param_1) + 0x48) = *(undefined4 *)(((unsigned char *)param_2) + 0x98);
  }
  else {
    uVar1 = *(ulong *)(((unsigned char *)param_2) + 0x88);
    pSVar2 = (SsEffectNode *)(*(SsEffectNode **)(((unsigned char *)param_2) + 0x90));
    if (((byte)((unsigned char *)param_2)[0x80] & 1) == 0) {
      pSVar2 = (SsEffectNode *)(((unsigned char *)param_2) + 0x81);
      uVar1 = (ulong)((byte)((unsigned char *)param_2)[0x80] >> 1);
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)param_1) + 0x30),(char *)pSVar2,uVar1);
    *(undefined4 *)(((unsigned char *)param_1) + 0x48) = *(undefined4 *)(((unsigned char *)param_2) + 0x98);
    uVar1 = (ulong)((byte)((unsigned char *)param_2)[0xa0] >> 1);
    pSVar2 = (SsEffectNode *)(((unsigned char *)param_2) + 0xa1);
    if (((byte)((unsigned char *)param_2)[0xa0] & 1) != 0) {
      uVar1 = *(ulong *)(((unsigned char *)param_2) + 0xa8);
      pSVar2 = (SsEffectNode *)(*(SsEffectNode **)(((unsigned char *)param_2) + 0xb0));
    }
    lift_string_assign((lift_string *)
           (((unsigned char *)param_1) + 0x50),(char *)pSVar2,uVar1);
  }
  *(undefined4 *)(((unsigned char *)param_1) + 8) = *(undefined4 *)(*(SsEffectBehavior **)(((unsigned char *)param_1) + 0x200) + 0xb0);
  SsEffectFunctionExecuter_initializeEffect(*(SsEffectBehavior **)(((unsigned char *)param_1) + 0x200),param_1);
  *(undefined4 *)(((unsigned char *)param_1) + 0x184) = *(undefined4 *)(((unsigned char *)self) + 0x40);
  if (((unsigned char *)param_1)[0x178] == (unsigned char)0x0) {
    if (*(char *)(*(long *)(((unsigned char *)self) + 8) + 0x2c) == '\0') goto LAB_00412728;
    iVar3 = *(int *)(*(long *)(((unsigned char *)self) + 8) + 0x28) * 0x1d95 + 0x1d95;
  }
  else {
    iVar3 = *(int *)(((unsigned char *)param_1) + 0x17c);
  }
  *(int *)(((unsigned char *)param_1) + 0x184) = iVar3;
LAB_00412728:
  *(int *)(((unsigned char *)param_1) + 0x6c) = (int)(*(float *)(((unsigned char *)param_1) + 0x144) + (float)*(int *)(((unsigned char *)param_1) + 0x6c));
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_initEmitter(0x312638UL, (void *)static_cast<void (*)(SsEffectRenderV2 *, SsEffectEmitter *, SsEffectNode *)>(&ss_SsEffectRenderV2_initEmitter));
