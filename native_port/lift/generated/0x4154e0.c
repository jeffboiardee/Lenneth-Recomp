#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x4154e0

/* ss_FuncParticleElementGravity_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleElementGravity_initializeParticle(FuncParticleElementGravity *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  *(undefined8 *)(((unsigned char *)param_3) + 0xd0) = *(undefined8 *)(((unsigned char *)param_1) + 0xc);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementGravity_initializeParticle(0x3154e0UL, (void *)static_cast<void (*)(FuncParticleElementGravity *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementGravity_initializeParticle));
