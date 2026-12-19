#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pause @ 0x4140b4

/* ss_SsEffectRenderV2_pause() */

void __thiscall ss_SsEffectRenderV2_pause(SsEffectRenderV2 *self)

{
  *(undefined2 *)(((unsigned char *)self) + 0x81) = 0x100;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderV2_pause(0x3140b4UL, (void *)static_cast<void (*)(SsEffectRenderV2 *)>(&ss_SsEffectRenderV2_pause));
