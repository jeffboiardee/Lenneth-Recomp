#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x415d70

/* ss_FuncParticleElementSize_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementSize_initializeParticle(FuncParticleElementSize *self,SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2
          ,SsEffectRenderParticle *param_3)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  
  fVar2 = *(float *)(((unsigned char *)param_1) + 0x10);
  fVar3 = *(float *)(((unsigned char *)param_1) + 0x14);
  uVar1 = (decltype(uVar1))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  *(float *)(((unsigned char *)param_3) + 0x90) = fVar2 + (fVar3 - fVar2) * ((float)(uVar1 >> 9 | 0x3f800000) + -1.0);
  fVar2 = *(float *)(((unsigned char *)param_1) + 0x1c);
  fVar3 = *(float *)(((unsigned char *)param_1) + 0x20);
  uVar1 = (decltype(uVar1))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  *(float *)(((unsigned char *)param_3) + 0x94) = fVar2 + (fVar3 - fVar2) * ((float)(uVar1 >> 9 | 0x3f800000) + -1.0);
  fVar2 = *(float *)(((unsigned char *)param_1) + 0x28);
  fVar3 = *(float *)(((unsigned char *)param_1) + 0x2c);
  uVar1 = (decltype(uVar1))CMersenneTwister_genrand_uint32(*(CMersenneTwister **)(((unsigned char *)param_2) + 0xb8));
  fVar2 = fVar2 + (fVar3 - fVar2) * ((float)(uVar1 >> 9 | 0x3f800000) + -1.0);
  *(ulong *)(((unsigned char *)param_3) + 0x90) =
       CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_3) + 0x90))) * fVar2,
                lift_f32lo(*(undefined8 *)(((unsigned char *)param_3) + 0x90)) * fVar2);
  *(undefined8 *)(((unsigned char *)param_3) + 0x98) = *(undefined8 *)(((unsigned char *)param_3) + 0x90);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementSize_initializeParticle(0x315d70UL, (void *)static_cast<void (*)(FuncParticleElementSize *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementSize_initializeParticle));
