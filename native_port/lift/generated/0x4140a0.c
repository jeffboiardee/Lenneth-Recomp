#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// play @ 0x4140a0

/* ss_SsEffectRenderV2_play() */

void __thiscall ss_SsEffectRenderV2_play(SsEffectRenderV2 *self)

{
  *(undefined2 *)(((unsigned char *)self) + 0x81) = 1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_play(0x3140a0UL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_play));
