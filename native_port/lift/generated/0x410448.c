#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// play @ 0x410448

/* ss_SsEffectRenderer_play() */

void __thiscall ss_SsEffectRenderer_play(SsEffectRenderer *self)

{
  *(undefined2 *)(((unsigned char *)self) + 0x10) = 1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_play(0x310448UL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_play));
