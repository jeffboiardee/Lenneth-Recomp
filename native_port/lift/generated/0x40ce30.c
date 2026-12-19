#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~SsEffectElementBase @ 0x40ce30

/* ss_SsEffectElementBase_dtor() */

void __thiscall ss_SsEffectElementBase_dtor(SsEffectElementBase *self)

{
  return;
}


static lift_fn_register lift_reg_ss_SsEffectElementBase_dtor(0x30ce30UL, (void *)static_cast<void (*)(SsEffectElementBase *)>(&ss_SsEffectElementBase_dtor));
