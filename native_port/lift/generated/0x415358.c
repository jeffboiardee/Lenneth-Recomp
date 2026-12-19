#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateParticle @ 0x415358

/* ss_EffectFuncBase_updateParticle(SsEffectElementBase*, SsEffectRenderEmitter*,
   SsEffectRenderParticle*) */

void ss_EffectFuncBase_updateParticle(SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2,
               SsEffectRenderParticle *param_3)

{
  return;
}


static lift_fn_register lift_reg_ss_EffectFuncBase_updateParticle(0x315358UL, (void *)static_cast<void (*)(SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_EffectFuncBase_updateParticle));
