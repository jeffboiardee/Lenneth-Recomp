#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x415f94

/* ss_FuncParticleElementTransSize_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementTransSize_updateParticle(FuncParticleElementTransSize *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  *(ulong *)(((unsigned char *)param_3) + 0x90) =
       CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_3) + 0xa0))) * *(float *)(((unsigned char *)param_3) + 0x38)
                + lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_3) + 0x98))),
                lift_f32lo(*(undefined8 *)(((unsigned char *)param_3) + 0xa0)) * *(float *)(((unsigned char *)param_3) + 0x38) +
                lift_f32lo(*(undefined8 *)(((unsigned char *)param_3) + 0x98)));
  return;
}

static lift_fn_register lift_reg_ss_FuncParticleElementTransSize_updateParticle_315f94(0x315f94UL, (void *)static_cast<void (*)(FuncParticleElementTransSize *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementTransSize_updateParticle));
