#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateEmmiter @ 0x415ffc

/* ss_FuncParticlePointGravity_updateEmmiter(SsEffectElementBase*, SsEffectRenderEmitter*)
    */

void ss_FuncParticlePointGravity_updateEmmiter(SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2)

{
  return;
}


static lift_fn_register lift_reg_ss_FuncParticlePointGravity_updateEmmiter(0x315ffcUL, (void *)static_cast<void (*)(SsEffectElementBase *, SsEffectRenderEmitter *)>(&ss_FuncParticlePointGravity_updateEmmiter));
