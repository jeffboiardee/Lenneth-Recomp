#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementGravity @ 0x4154dc

/* ss_FuncParticleElementGravity_dtor() */

void __thiscall
ss_FuncParticleElementGravity_dtor(FuncParticleElementGravity *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementGravity_dtor(0x3154dcUL, (void *)static_cast<void (*)(FuncParticleElementGravity *)>(&ss_FuncParticleElementGravity_dtor));
