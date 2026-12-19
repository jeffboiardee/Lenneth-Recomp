#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleInfiniteEmitEnabled @ 0x41609c

/* ss_FuncParticleInfiniteEmitEnabled_dtor() */

void __thiscall
ss_FuncParticleInfiniteEmitEnabled_dtor(FuncParticleInfiniteEmitEnabled *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleInfiniteEmitEnabled_dtor(0x31609cUL, (void *)static_cast<void (*)(FuncParticleInfiniteEmitEnabled *)>(&ss_FuncParticleInfiniteEmitEnabled_dtor));
