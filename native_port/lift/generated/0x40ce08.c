#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementPosition @ 0x40ce08

/* ss_ParticleElementPosition_dtor() */

void __thiscall ss_ParticleElementPosition_dtor(ParticleElementPosition *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementPosition_dtor(0x30ce08UL, (void *)static_cast<void (*)(ParticleElementPosition *)>(&ss_ParticleElementPosition_dtor));
