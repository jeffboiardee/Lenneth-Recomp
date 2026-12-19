#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementTangentialAcceleration @ 0x40ce18

/* ss_ParticleElementTangentialAcceleration_dtor() */

void __thiscall
ss_ParticleElementTangentialAcceleration_dtor(ParticleElementTangentialAcceleration *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementTangentialAcceleration_dtor(0x30ce18UL, (void *)static_cast<void (*)(ParticleElementTangentialAcceleration *)>(&ss_ParticleElementTangentialAcceleration_dtor));
