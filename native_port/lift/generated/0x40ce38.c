#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~ParticleTurnToDirectionEnabled @ 0x40ce38

/* ss_ParticleTurnToDirectionEnabled_dtor() */

void __thiscall
ss_ParticleTurnToDirectionEnabled_dtor(ParticleTurnToDirectionEnabled *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_ParticleTurnToDirectionEnabled_dtor(0x30ce38UL, (void *)static_cast<void (*)(ParticleTurnToDirectionEnabled *)>(&ss_ParticleTurnToDirectionEnabled_dtor));
