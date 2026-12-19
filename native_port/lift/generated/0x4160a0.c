#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x4160a0

/* ss_FuncParticleInfiniteEmitEnabled_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void ss_FuncParticleInfiniteEmitEnabled_initializeParticle(SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2,
               SsEffectRenderParticle *param_3)

{
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleInfiniteEmitEnabled_initializeParticle(0x3160a0UL, (void *)static_cast<void (*)(SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleInfiniteEmitEnabled_initializeParticle));
