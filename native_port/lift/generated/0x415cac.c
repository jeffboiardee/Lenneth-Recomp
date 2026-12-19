#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementAlphaFade @ 0x415cac

/* ss_FuncParticleElementAlphaFade_dtor() */

void __thiscall
ss_FuncParticleElementAlphaFade_dtor(FuncParticleElementAlphaFade *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementAlphaFade_dtor(0x315cacUL, (void *)static_cast<void (*)(FuncParticleElementAlphaFade *)>(&ss_FuncParticleElementAlphaFade_dtor));
