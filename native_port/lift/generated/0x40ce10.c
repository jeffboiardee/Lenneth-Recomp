#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementRotationTrans @ 0x40ce10

/* ss_ParticleElementRotationTrans_dtor() */

void __thiscall
ss_ParticleElementRotationTrans_dtor(ParticleElementRotationTrans *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementRotationTrans_dtor(0x30ce10UL, (void *)static_cast<void (*)(ParticleElementRotationTrans *)>(&ss_ParticleElementRotationTrans_dtor));
