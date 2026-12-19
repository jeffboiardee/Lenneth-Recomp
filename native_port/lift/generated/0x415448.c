#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementRndSeedChange @ 0x415448

/* ss_FuncParticleElementRndSeedChange_dtor() */

void __thiscall
ss_FuncParticleElementRndSeedChange_dtor(FuncParticleElementRndSeedChange *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRndSeedChange_dtor(0x315448UL, (void *)static_cast<void (*)(FuncParticleElementRndSeedChange *)>(&ss_FuncParticleElementRndSeedChange_dtor));
