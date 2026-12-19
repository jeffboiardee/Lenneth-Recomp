#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementInitColor @ 0x40ce1c

/* ss_ParticleElementInitColor_dtor() */

void __thiscall
ss_ParticleElementInitColor_dtor(ParticleElementInitColor *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementInitColor_dtor(0x30ce1cUL, (void *)static_cast<void (*)(ParticleElementInitColor *)>(&ss_ParticleElementInitColor_dtor));
