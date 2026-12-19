#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementGravity @ 0x40ce04

/* ss_ParticleElementGravity_dtor() */

void __thiscall ss_ParticleElementGravity_dtor(ParticleElementGravity *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementGravity_dtor(0x30ce04UL, (void *)static_cast<void (*)(ParticleElementGravity *)>(&ss_ParticleElementGravity_dtor));
