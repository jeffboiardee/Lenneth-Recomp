#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x4155c4

/* ss_FuncParticleElementPosition_initalizeEffect(SsEffectElementBase*, SsEffectEmitter*)
    */

void __thiscall
ss_FuncParticleElementPosition_initalizeEffect(FuncParticleElementPosition *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2)

{
  undefined4 uVar1;
  float fVar2;
  float fVar3;
  
  ((unsigned char *)param_2)[0xc4] = (unsigned char)0x1;
  uVar1 = *(undefined4 *)(((unsigned char *)param_1) + 0x1c);
  *(undefined4 *)(((unsigned char *)param_2) + 200) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
  *(undefined4 *)(((unsigned char *)param_2) + 0xcc) = uVar1;
  fVar2 = *(float *)(((unsigned char *)param_1) + 0x1c);
  fVar3 = *(float *)(((unsigned char *)param_1) + 0x20);
  *(float *)(((unsigned char *)param_2) + 0xd0) = *(float *)(((unsigned char *)param_1) + 0x14) - *(float *)(((unsigned char *)param_1) + 0x10);
  *(float *)(((unsigned char *)param_2) + 0xd4) = fVar3 - fVar2;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementPosition_initalizeEffect(0x3155c4UL, (void *)static_cast<void (*)(FuncParticleElementPosition *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementPosition_initalizeEffect));
