#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ispause @ 0x4140d4

/* ss_SsEffectRenderV2_ispause() */

unsigned long __thiscall ss_SsEffectRenderV2_ispause(SsEffectRenderV2 *self)

{
  return ((unsigned char *)self)[0x82];
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_ispause(0x3140d4UL, (void *)static_cast<unsigned long (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_ispause));
