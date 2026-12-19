#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x4156c4

/* ss_FuncParticleElementRotationTrans_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementRotationTrans_initializeParticle(FuncParticleElementRotationTrans *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  if (*(float *)(((unsigned char *)param_3) + 0x34) == 0.0) {
    return;
  }
  *(float *)(((unsigned char *)param_3) + 0x88) = *(float *)(((unsigned char *)param_3) + 0x84) * *(float *)(((unsigned char *)param_1) + 0xc);
  *(float *)(((unsigned char *)param_3) + 0x8c) = *(float *)(((unsigned char *)param_3) + 0x84);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRotationTrans_initializeParticle(0x3156c4UL, (void *)static_cast<void (*)(FuncParticleElementRotationTrans *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementRotationTrans_initializeParticle));
