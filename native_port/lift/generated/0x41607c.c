#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initializeParticle @ 0x41607c

/* ss_FuncParticleTurnToDirectionEnabled_initializeParticle(SsEffectElementBase*,
   SsEffectRenderEmitter*, SsEffectRenderParticle*) */

void __thiscall
ss_FuncParticleTurnToDirectionEnabled_initializeParticle(FuncParticleTurnToDirectionEnabled *self,SsEffectElementBase *param_1,
          SsEffectRenderEmitter *param_2,SsEffectRenderParticle *param_3)

{
  ((unsigned char *)param_3)[0xe4] = (unsigned char)0x1;
  return;
}

static lift_fn_register lift_reg_ss_FuncParticleTurnToDirectionEnabled_initializeParticle_31607c(0x31607cUL, (void *)static_cast<void (*)(FuncParticleTurnToDirectionEnabled *, SsEffectElementBase *, SsEffectRenderEmitter *, SsEffectRenderParticle *)>(&ss_FuncParticleTurnToDirectionEnabled_initializeParticle));
