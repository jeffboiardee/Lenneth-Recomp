#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x410a0c

/* ss_SsEffectRenderAtom_update(float) */

void ss_SsEffectRenderAtom_update(float param_1)

{
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderAtom_update(0x310a0cUL, (void *)static_cast<void (*)(float)>(&ss_SsEffectRenderAtom_update));
