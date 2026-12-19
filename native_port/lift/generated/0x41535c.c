#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x41535c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_FuncParticleElementBasic_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*) */

void __thiscall
ss_FuncParticleElementBasic_initalizeEffect(FuncParticleElementBasic *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  float fVar6;
  
  *(undefined4 *)(((unsigned char *)param_2) + 0x68) = *(undefined4 *)(((unsigned char *)param_1) + 0x3c);
  *(undefined4 *)(((unsigned char *)param_2) + 0x78) = *(undefined4 *)(((unsigned char *)param_1) + 0xc);
  *(undefined4 *)(((unsigned char *)param_2) + 0x70) = *(undefined4 *)(((unsigned char *)param_1) + 0x30);
  *(undefined4 *)(((unsigned char *)param_2) + 0x6c) = *(undefined4 *)(((unsigned char *)param_1) + 0x34);
  uVar3 = *(undefined4 *)(((unsigned char *)param_1) + 0x38);
  *(undefined4 *)(((unsigned char *)param_2) + 0x7c) = 10;
  ((unsigned char *)param_2)[0x84] = (unsigned char)0x0;
  *(undefined4 *)(((unsigned char *)param_2) + 0x94) = 0;
  *(undefined4 *)(((unsigned char *)param_2) + 0x74) = uVar3;
  uVar5 = (decltype(uVar5))lift_load(&_UNK_009ca528, 0, 8);
  uVar4 = (decltype(uVar4))lift_load(&_DAT_009ca520, 0, 8);
  *(undefined4 *)(((unsigned char *)param_2) + 0x7c) = *(undefined4 *)(((unsigned char *)param_1) + 0x20);
  iVar1 = *(int *)(((unsigned char *)param_1) + 0x20);
  iVar2 = *(int *)(((unsigned char *)param_1) + 0x24);
  *(undefined8 *)(((unsigned char *)param_2) + 0xa0) = uVar5;
  *(undefined8 *)(((unsigned char *)param_2) + 0x98) = uVar4;
  *(int *)(((unsigned char *)param_2) + 0x80) = iVar2 - iVar1;
  *(undefined4 *)(((unsigned char *)param_2) + 0xa8) = *(undefined4 *)(((unsigned char *)param_1) + 0x14);
  *(float *)(((unsigned char *)param_2) + 0xac) = *(float *)(((unsigned char *)param_1) + 0x18) - *(float *)(((unsigned char *)param_1) + 0x14);
  *(float *)(((unsigned char *)param_2) + 0xb0) = (*(float *)(((unsigned char *)param_1) + 0x28) + 90.0) * 0.017453292;
  fVar6 = *(float *)(((unsigned char *)param_1) + 0x2c);
  ((unsigned char *)param_2)[0xf8] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0xb8] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0xec] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x104] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x128] = (unsigned char)0x0;
  *(undefined4 *)(((unsigned char *)param_2) + 0x144) = 0;
  ((unsigned char *)param_2)[0x10d] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x116] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x148] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x158] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x164] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x170] = (unsigned char)0x0;
  ((unsigned char *)param_2)[0x178] = (unsigned char)0x0;
  *(undefined8 *)(((unsigned char *)param_2) + 0xbc) = 0;
  ((unsigned char *)param_2)[0xc4] = (unsigned char)0x0;
  *(undefined8 *)(((unsigned char *)param_2) + 200) = 0;
  *(undefined8 *)(((unsigned char *)param_2) + 0xd0) = 0;
  *(float *)(((unsigned char *)param_2) + 0xb4) = fVar6 * 0.017453292;
  ((unsigned char *)param_2)[0xd8] = (unsigned char)0x0;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementBasic_initalizeEffect(0x31535cUL, (void *)static_cast<void (*)(FuncParticleElementBasic *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementBasic_initalizeEffect));
