#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleElementSize @ 0x415d6c

/* ss_FuncParticleElementSize_dtor() */

void __thiscall ss_FuncParticleElementSize_dtor(FuncParticleElementSize *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleElementSize_dtor(0x315d6cUL, (void *)static_cast<void (*)(FuncParticleElementSize *)>(&ss_FuncParticleElementSize_dtor));
