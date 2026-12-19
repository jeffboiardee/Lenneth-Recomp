#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementTransSpeed @ 0x415770

/* ss_FuncParticleElementTransSpeed_dtor() */

void __thiscall
ss_FuncParticleElementTransSpeed_dtor(FuncParticleElementTransSpeed *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementTransSpeed_dtor(0x315770UL, (void *)static_cast<void (*)(FuncParticleElementTransSpeed *)>(&ss_FuncParticleElementTransSpeed_dtor));
