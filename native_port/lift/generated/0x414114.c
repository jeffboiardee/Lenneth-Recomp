#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isWarning @ 0x414114

/* ss_SsEffectRenderV2_isWarning() */

unsigned long __thiscall ss_SsEffectRenderV2_isWarning(SsEffectRenderV2 *self)

{
  return ((unsigned char *)self)[0x88];
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_isWarning(0x314114UL, (void *)static_cast<unsigned long (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_isWarning));
