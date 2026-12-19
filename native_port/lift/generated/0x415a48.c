#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementTransColor @ 0x415a48

/* ss_FuncParticleElementTransColor_dtor() */

void __thiscall
ss_FuncParticleElementTransColor_dtor(FuncParticleElementTransColor *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTransColor_dtor(0x315a48UL, (void *)static_cast<void (*)(FuncParticleElementTransColor *)>(&ss_FuncParticleElementTransColor_dtor));
