#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticlePointGravity @ 0x415ff4

/* ss_FuncParticlePointGravity_dtor() */

void __thiscall
ss_FuncParticlePointGravity_dtor(FuncParticlePointGravity *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticlePointGravity_dtor(0x315ff4UL, (void *)static_cast<void (*)(FuncParticlePointGravity *)>(&ss_FuncParticlePointGravity_dtor));
