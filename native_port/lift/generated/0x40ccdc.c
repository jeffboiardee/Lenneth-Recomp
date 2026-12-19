#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectBehavior @ 0x40ccdc

/* ss_SsEffectBehavior_dtor() */

void __thiscall ss_SsEffectBehavior_dtor__0x40ccdc(SsEffectBehavior *self)

{
  ss_SsEffectBehavior_dtor(self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_ss_SsEffectBehavior_dtor__0x40ccdc(0x30ccdcUL, (void *)static_cast<void (*)(SsEffectBehavior *)>(&ss_SsEffectBehavior_dtor__0x40ccdc));
