#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleElementSize @ 0x40ce28

/* ss_ParticleElementSize_dtor() */

void __thiscall ss_ParticleElementSize_dtor(ParticleElementSize *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleElementSize_dtor(0x30ce28UL, (void *)static_cast<void (*)(ParticleElementSize *)>(&ss_ParticleElementSize_dtor));
