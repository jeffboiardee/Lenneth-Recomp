#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementTransSpeed @ 0x40ce14

/* ss_ParticleElementTransSpeed_dtor() */

void __thiscall
ss_ParticleElementTransSpeed_dtor(ParticleElementTransSpeed *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementTransSpeed_dtor(0x30ce14UL, (void *)static_cast<void (*)(ParticleElementTransSpeed *)>(&ss_ParticleElementTransSpeed_dtor));
