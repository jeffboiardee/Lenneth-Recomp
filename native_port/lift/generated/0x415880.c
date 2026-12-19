#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementInitColor @ 0x415880

/* ss_FuncParticleElementInitColor_dtor() */

void __thiscall
ss_FuncParticleElementInitColor_dtor(FuncParticleElementInitColor *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementInitColor_dtor(0x315880UL, (void *)static_cast<void (*)(FuncParticleElementInitColor *)>(&ss_FuncParticleElementInitColor_dtor));
