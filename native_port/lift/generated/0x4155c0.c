#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x4155c0

/* ss_FuncParticleElementPosition_updateParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void ss_FuncParticleElementPosition_updateParticle(SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2,
               SsEffectRenderParticle *param_3)

{
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementPosition_updateParticle(0x3155c0UL, (void *)static_cast<void (*)(SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleElementPosition_updateParticle));
