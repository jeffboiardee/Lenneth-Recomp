#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~EffectFuncBase @ 0x414f84

/* ss_EffectFuncBase_dtor() */

void __thiscall ss_EffectFuncBase_dtor(EffectFuncBase *self)

{
  return;
}


static lift_fn_register lift_reg_ss_EffectFuncBase_dtor(0x314f84UL, (void *)static_cast<void (*)(EffectFuncBase *)>(&ss_EffectFuncBase_dtor));
