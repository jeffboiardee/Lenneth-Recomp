#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementTransSize @ 0x40ce2c

/* ss_ParticleElementTransSize_dtor() */

void __thiscall
ss_ParticleElementTransSize_dtor(ParticleElementTransSize *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementTransSize_dtor(0x30ce2cUL, (void *)static_cast<void (*)(ParticleElementTransSize *)>(&ss_ParticleElementTransSize_dtor));
