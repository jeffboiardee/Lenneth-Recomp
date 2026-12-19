#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initalizeEmmiter @ 0x415ff8

/* ss_FuncParticlePointGravity_initalizeEmmiter(SsEffectElementBase*,
   SsEffectRenderEmitter*) */

void ss_FuncParticlePointGravity_initalizeEmmiter(SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2)

{
  return;
}


static lift_fn_register lift_reg_ss_FuncParticlePointGravity_initalizeEmmiter(0x315ff8UL, (void *)static_cast<void (*)(SsEffectElementBase *, SsEffectRenderEmitter *)>(&ss_FuncParticlePointGravity_initalizeEmmiter));
