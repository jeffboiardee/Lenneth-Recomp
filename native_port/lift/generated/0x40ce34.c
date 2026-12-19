#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticlePointGravity @ 0x40ce34

/* ss_ParticlePointGravity_dtor() */

void __thiscall ss_ParticlePointGravity_dtor(ParticlePointGravity *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticlePointGravity_dtor(0x30ce34UL, (void *)static_cast<void (*)(ParticlePointGravity *)>(&ss_ParticlePointGravity_dtor));
