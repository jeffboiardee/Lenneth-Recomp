#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isInfinity @ 0x41410c

/* ss_SsEffectRenderV2_isInfinity() */

unsigned long __thiscall ss_SsEffectRenderV2_isInfinity(SsEffectRenderV2 *self)

{
  return ((unsigned char *)self)[0x70];
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_isInfinity(0x31410cUL, (void *)static_cast<unsigned long (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_isInfinity));
