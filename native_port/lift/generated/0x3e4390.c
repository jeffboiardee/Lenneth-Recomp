#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CSprSSBP @ 0x3e4390

/* CSprSSBP_CSprSSBP(int) */

void __thiscall CSprSSBP_CSprSSBP(CSprSSBP *self,int param_1)

{
  CSprSSBP_init(self);
  *(int *)(((unsigned char *)self) + 0xc) = param_1;
  return;
}


static lift_fn_register lift_reg_CSprSSBP_CSprSSBP(0x2e4390UL, (void *)static_cast<void (*)(CSprSSBP *, int)>(&CSprSSBP_CSprSSBP));
