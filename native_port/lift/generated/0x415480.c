#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementDelay @ 0x415480

/* ss_FuncParticleElementDelay_dtor() */

void __thiscall
ss_FuncParticleElementDelay_dtor(FuncParticleElementDelay *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementDelay_dtor(0x315480UL, (void *)static_cast<void (*)(FuncParticleElementDelay *)>(&ss_FuncParticleElementDelay_dtor));
