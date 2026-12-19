#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateEmmiter @ 0x4151f4

/* ss_EffectFuncBase_updateEmmiter(SsEffectElementBase*, SsEffectRenderEmitter*) */

void ss_EffectFuncBase_updateEmmiter(SsEffectElementBase *param_1,SsEffectRenderEmitter *param_2)

{
  return;
}


static lift_fn_register lift_reg_ss_EffectFuncBase_updateEmmiter(0x3151f4UL, (void *)static_cast<void (*)(SsEffectElementBase *, SsEffectRenderEmitter *)>(&ss_EffectFuncBase_updateEmmiter));
