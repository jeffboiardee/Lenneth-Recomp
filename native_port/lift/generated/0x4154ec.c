#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x4154ec

/* ss_FuncParticleElementGravity_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementGravity_updateParticle(FuncParticleElementGravity *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  *(ulong *)(((unsigned char *)param_3) + 0xd0) =
       CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_1) + 0xc))) * *(float *)(((unsigned char *)param_3) + 0x38),
                lift_f32lo(*(undefined8 *)(((unsigned char *)param_1) + 0xc)) * *(float *)(((unsigned char *)param_3) + 0x38));
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementGravity_updateParticle(0x3154ecUL, (void *)static_cast<void (*)(FuncParticleElementGravity *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementGravity_updateParticle));
