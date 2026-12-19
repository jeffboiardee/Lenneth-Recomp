#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x4157c8

/* ss_FuncParticleElementTransSpeed_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementTransSpeed_updateParticle(FuncParticleElementTransSpeed *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  *(float *)(((unsigned char *)param_3) + 0xb4) =
       *(float *)(((unsigned char *)param_3) + 0xb8) +
       (*(float *)(((unsigned char *)param_3) + 0x38) / *(float *)(((unsigned char *)param_3) + 0x34)) *
       (*(float *)(((unsigned char *)param_3) + 0xbc) - *(float *)(((unsigned char *)param_3) + 0xb8));
  return;
}

static lift_fn_register lift_reg_ss_FuncParticleElementTransSpeed_updateParticle_3157c8(0x3157c8UL, (void *)static_cast<void (*)(FuncParticleElementTransSpeed *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementTransSpeed_updateParticle));
