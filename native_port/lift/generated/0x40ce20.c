#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementTransColor @ 0x40ce20

/* ss_ParticleElementTransColor_dtor() */

void __thiscall
ss_ParticleElementTransColor_dtor(ParticleElementTransColor *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementTransColor_dtor(0x30ce20UL, (void *)static_cast<void (*)(ParticleElementTransColor *)>(&ss_ParticleElementTransColor_dtor));
