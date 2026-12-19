#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementRotationTrans @ 0x4156c0

/* ss_FuncParticleElementRotationTrans_dtor() */

void __thiscall
ss_FuncParticleElementRotationTrans_dtor(FuncParticleElementRotationTrans *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementRotationTrans_dtor(0x3156c0UL, (void *)static_cast<void (*)(FuncParticleElementRotationTrans *)>(&ss_FuncParticleElementRotationTrans_dtor));
