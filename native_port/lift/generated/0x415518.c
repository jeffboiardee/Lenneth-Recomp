#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x415518

/* ss_FuncParticleElementPosition_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementPosition_initializeParticle(FuncParticleElementPosition *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar2 = *(float *)(((unsigned char *)param_3) + 0x68);
  fVar3 = *(float *)(((unsigned char *)param_1) + 0x10);
  fVar4 = *(float *)(((unsigned char *)param_1) + 0x14);
  uVar1 = (decltype(uVar1))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  *(float *)(((unsigned char *)param_3) + 0x78) =
       fVar2 + fVar3 + (fVar4 - fVar3) * ((float)(uVar1 >> 9 | 0x3f800000) + -1.0);
  fVar4 = *(float *)(((unsigned char *)param_3) + 0x6c);
  fVar2 = *(float *)(((unsigned char *)param_1) + 0x1c);
  fVar3 = *(float *)(((unsigned char *)param_1) + 0x20);
  uVar1 = (decltype(uVar1))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  *(float *)(((unsigned char *)param_3) + 0x7c) =
       fVar4 + fVar2 + (fVar3 - fVar2) * ((float)(uVar1 >> 9 | 0x3f800000) + -1.0);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementPosition_initializeParticle(0x315518UL, (void *)static_cast<void (*)(FuncParticleElementPosition *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementPosition_initializeParticle));
