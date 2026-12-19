#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementPosition @ 0x415514

/* ss_FuncParticleElementPosition_dtor() */

void __thiscall
ss_FuncParticleElementPosition_dtor(FuncParticleElementPosition *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementPosition_dtor(0x315514UL, (void *)static_cast<void (*)(FuncParticleElementPosition *)>(&ss_FuncParticleElementPosition_dtor));
