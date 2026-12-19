#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleInfiniteEmitEnabled @ 0x40ce3c

/* ss_ParticleInfiniteEmitEnabled_dtor() */

void __thiscall
ss_ParticleInfiniteEmitEnabled_dtor(ParticleInfiniteEmitEnabled *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleInfiniteEmitEnabled_dtor(0x30ce3cUL, (void *)static_cast<void (*)(ParticleInfiniteEmitEnabled *)>(&ss_ParticleInfiniteEmitEnabled_dtor));
