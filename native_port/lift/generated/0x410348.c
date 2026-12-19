#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectRenderer @ 0x410348

/* ss_SsEffectRenderer_dtor() */

void __thiscall ss_SsEffectRenderer_dtor__0x410348(SsEffectRenderer *self)

{
  ss_SsEffectRenderer_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderer_dtor__0x410348(0x310348UL, (void *)static_cast<void (*)(SsEffectRenderer *)>(&ss_SsEffectRenderer_dtor__0x410348));
