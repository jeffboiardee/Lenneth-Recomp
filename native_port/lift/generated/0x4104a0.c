#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// draw @ 0x4104a0

/* ss_SsEffectRenderAtom_draw(SsEffectRenderer*) */

void ss_SsEffectRenderAtom_draw(SsEffectRenderer *param_1)

{
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderAtom_draw(0x3104a0UL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderAtom_draw));
