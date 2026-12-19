#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetColor @ 0x3e7538

/* CSprSSBP_StInfoSSAE_SetColor(int) */

undefined8 __thiscall CSprSSBP_StInfoSSAE_SetColor(StInfoSSAE *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x6c) = param_1;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetColor(0x2e7538UL, (void *)static_cast<undefined8 (*)(StInfoSSAE *, int)>(&CSprSSBP_StInfoSSAE_SetColor));
