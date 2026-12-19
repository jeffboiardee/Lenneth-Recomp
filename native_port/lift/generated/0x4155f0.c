#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementRotation @ 0x4155f0

/* ss_FuncParticleElementRotation_dtor() */

void __thiscall
ss_FuncParticleElementRotation_dtor(FuncParticleElementRotation *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRotation_dtor(0x3155f0UL, (void *)static_cast<void (*)(FuncParticleElementRotation *)>(&ss_FuncParticleElementRotation_dtor));
