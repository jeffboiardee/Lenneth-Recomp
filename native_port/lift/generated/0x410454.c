#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// stop @ 0x410454

/* ss_SsEffectRenderer_stop() */

void __thiscall ss_SsEffectRenderer_stop(SsEffectRenderer *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x10) = 0x0;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_stop(0x310454UL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_stop));
