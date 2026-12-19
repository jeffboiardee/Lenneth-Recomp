#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// DestroySSAE @ 0x3e524c

/* CSprSSBP_DestroySSAE(CSprSSBP::StInfoSSAE*) */

void __thiscall CSprSSBP_DestroySSAE(CSprSSBP *self,StInfoSSAE *param_1)

{
  if (param_1 != (StInfoSSAE *)0x0) {
    StInfoSSAE_Clean(param_1);
    *(int *)(((unsigned char *)self) + 8) = *(int *)(((unsigned char *)self) + 8) + -1;
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_DestroySSAE(0x2e524cUL, (void *)static_cast<void (*)(CSprSSBP *, StInfoSSAE *)>(&CSprSSBP_DestroySSAE));
