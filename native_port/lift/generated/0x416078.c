#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~FuncParticleTurnToDirectionEnabled @ 0x416078

/* ss_FuncParticleTurnToDirectionEnabled_dtor() */

void __thiscall
ss_FuncParticleTurnToDirectionEnabled_dtor(FuncParticleTurnToDirectionEnabled *self)

{
  lift_icall((void *)&PTR_operator_delete_00bb3470, self);
  return;
}


static lift_fn_register lift_reg_ss_FuncParticleTurnToDirectionEnabled_dtor(0x316078UL, (void *)static_cast<void (*)(FuncParticleTurnToDirectionEnabled *)>(&ss_FuncParticleTurnToDirectionEnabled_dtor));
