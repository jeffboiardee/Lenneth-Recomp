#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementAlphaFade @ 0x40ce24

/* ss_ParticleElementAlphaFade_dtor() */

void __thiscall
ss_ParticleElementAlphaFade_dtor(ParticleElementAlphaFade *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementAlphaFade_dtor(0x30ce24UL, (void *)static_cast<void (*)(ParticleElementAlphaFade *)>(&ss_ParticleElementAlphaFade_dtor));
