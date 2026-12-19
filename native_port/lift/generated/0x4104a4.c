#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// debugdraw @ 0x4104a4

/* ss_SsEffectRenderAtom_debugdraw() */

void ss_SsEffectRenderAtom_debugdraw(void)

{
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderAtom_debugdraw(0x3104a4UL, (void *)static_cast<void (*)()>(&ss_SsEffectRenderAtom_debugdraw));
