#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x4156e8

/* ss_FuncParticleElementRotationTrans_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementRotationTrans_updateParticle(FuncParticleElementRotationTrans *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  float fVar1;
  
  if (*(float *)(((unsigned char *)param_3) + 0x34) * *(float *)(((unsigned char *)param_1) + 0x10) == 0.0) {
    *(float *)(((unsigned char *)param_3) + 0x84) =
         *(float *)(((unsigned char *)param_3) + 0x8c) + (*(float *)(((unsigned char *)param_3) + 0x88) - *(float *)(((unsigned char *)param_3) + 0x8c));
    return;
  }
  fVar1 = *(float *)(((unsigned char *)param_3) + 0x38) /
          (*(float *)(((unsigned char *)param_3) + 0x34) * (*(float *)(((unsigned char *)param_1) + 0x10) / 100.0));
  if (1.0 < fVar1) {
    fVar1 = 1.0;
  }
  *(float *)(((unsigned char *)param_3) + 0x84) =
       *(float *)(((unsigned char *)param_3) + 0x8c) +
       (*(float *)(((unsigned char *)param_3) + 0x88) - *(float *)(((unsigned char *)param_3) + 0x8c)) * fVar1;
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRotationTrans_updateParticle(0x3156e8UL, (void *)static_cast<void (*)(FuncParticleElementRotationTrans *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementRotationTrans_updateParticle));
