#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isplay @ 0x4140cc

/* ss_SsEffectRenderV2_isplay() */

unsigned long __thiscall ss_SsEffectRenderV2_isplay(SsEffectRenderV2 *self)

{
  return ((unsigned char *)self)[0x81];
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_isplay(0x3140ccUL, (void *)static_cast<unsigned long (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_isplay));
