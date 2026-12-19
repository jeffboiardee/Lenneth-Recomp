#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// count @ 0x410a10

/* ss_SsEffectRenderAtom_count() */

void ss_SsEffectRenderAtom_count(void)

{
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderAtom_count(0x310a10UL, (void *)static_cast<void (*)()>(&ss_SsEffectRenderAtom_count));
