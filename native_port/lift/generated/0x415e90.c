#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementTransSize @ 0x415e90

/* ss_FuncParticleElementTransSize_dtor() */

void __thiscall
ss_FuncParticleElementTransSize_dtor(FuncParticleElementTransSize *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTransSize_dtor(0x315e90UL, (void *)static_cast<void (*)(FuncParticleElementTransSize *)>(&ss_FuncParticleElementTransSize_dtor));
