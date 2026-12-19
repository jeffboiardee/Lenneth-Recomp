#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementDelay @ 0x40ce00

/* ss_ParticleElementDelay_dtor() */

void __thiscall ss_ParticleElementDelay_dtor(ParticleElementDelay *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementDelay_dtor(0x30ce00UL, (void *)static_cast<void (*)(ParticleElementDelay *)>(&ss_ParticleElementDelay_dtor));
