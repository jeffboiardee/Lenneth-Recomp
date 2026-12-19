#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEffect @ 0x4157e8

/* ss_FuncParticleElementTransSpeed_initalizeEffect(SsEffectElementBase*,
   SsEffectEmitter*) */

void __thiscall
ss_FuncParticleElementTransSpeed_initalizeEffect(FuncParticleElementTransSpeed *self,SsEffectElementBase *param_1,SsEffectEmitter *param_2
          )

{
  ((unsigned char *)param_2)[0x164] = (unsigned char)0x1;
  *(undefined4 *)(((unsigned char *)param_2) + 0x168) = *(undefined4 *)(((unsigned char *)param_1) + 0x10);
  *(float *)(((unsigned char *)param_2) + 0x16c) = *(float *)(((unsigned char *)param_1) + 0x14) - *(float *)(((unsigned char *)param_1) + 0x10);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTransSpeed_initalizeEffect(0x3157e8UL, (void *)static_cast<void (*)(FuncParticleElementTransSpeed *, SsEffectElementBase *, SsEffectEmitter *)>(&ss_FuncParticleElementTransSpeed_initalizeEffect));
