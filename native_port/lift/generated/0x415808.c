#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementTangentialAcceleration @ 0x415808

/* ss_FuncParticleElementTangentialAcceleration_dtor() */

void __thiscall
ss_FuncParticleElementTangentialAcceleration_dtor(FuncParticleElementTangentialAcceleration *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTangentialAcceleration_dtor(0x315808UL, (void *)static_cast<void (*)(FuncParticleElementTangentialAcceleration *)>(&ss_FuncParticleElementTangentialAcceleration_dtor));
