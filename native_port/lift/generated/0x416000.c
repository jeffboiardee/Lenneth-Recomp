#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x416000

/* ss_FuncParticlePointGravity_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void ss_FuncParticlePointGravity_initializeParticle(SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2,
               SsEffectRenderParticle *param_3)

{
  return;
}


static lift_fn_register lift_reg_ss_FuncParticlePointGravity_initializeParticle(0x316000UL, (void *)static_cast<void (*)(SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticlePointGravity_initializeParticle));
