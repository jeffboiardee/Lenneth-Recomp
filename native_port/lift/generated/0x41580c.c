#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x41580c

/* ss_FuncParticleElementTangentialAcceleration_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementTangentialAcceleration_initializeParticle(FuncParticleElementTangentialAcceleration *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  
  fVar2 = *(float *)(((unsigned char *)param_1) + 0x10);
  fVar3 = *(float *)(((unsigned char *)param_1) + 0x14);
  uVar1 = (decltype(uVar1))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  *(float *)(((unsigned char *)param_3) + 0xdc) = fVar2 + (fVar3 - fVar2) * ((float)(uVar1 >> 9 | 0x3f800000) + -1.0);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTangentialAcceleration_initializeParticle(0x31580cUL, (void *)static_cast<void (*)(FuncParticleElementTangentialAcceleration *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementTangentialAcceleration_initializeParticle));
