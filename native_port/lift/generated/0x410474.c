#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPlayStatus @ 0x410474

/* ss_SsEffectRenderer_getPlayStatus() */

unsigned long __thiscall ss_SsEffectRenderer_getPlayStatus(SsEffectRenderer *self)

{
  return ((unsigned char *)self)[0x10];
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_getPlayStatus(0x310474UL, (void *)static_cast<unsigned long (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_getPlayStatus));
