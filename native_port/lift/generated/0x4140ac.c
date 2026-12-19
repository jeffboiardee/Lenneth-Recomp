#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stop @ 0x4140ac

/* ss_SsEffectRenderV2_stop() */

void __thiscall ss_SsEffectRenderV2_stop(SsEffectRenderV2 *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x81) = 0x0;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_stop(0x3140acUL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_stop));
