#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isloop @ 0x4140dc

/* ss_SsEffectRenderV2_isloop() */

unsigned long __thiscall ss_SsEffectRenderV2_isloop(SsEffectRenderV2 *self)

{
  return ((unsigned char *)self)[0x83];
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_isloop(0x3140dcUL, (void *)static_cast<unsigned long (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_isloop));
