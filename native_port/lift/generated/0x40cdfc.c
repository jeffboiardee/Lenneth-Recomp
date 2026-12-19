#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementRndSeedChange @ 0x40cdfc

/* ss_ParticleElementRndSeedChange_dtor() */

void __thiscall
ss_ParticleElementRndSeedChange_dtor(ParticleElementRndSeedChange *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementRndSeedChange_dtor(0x30cdfcUL, (void *)static_cast<void (*)(ParticleElementRndSeedChange *)>(&ss_ParticleElementRndSeedChange_dtor));
