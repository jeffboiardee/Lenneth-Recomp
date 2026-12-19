#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetPrio @ 0x3e7644

/* CSprSSBP_StInfoSSAE_SetPrio(int) */

undefined8 __thiscall CSprSSBP_StInfoSSAE_SetPrio(StInfoSSAE *self,int param_1)

{
  *(float *)(((unsigned char *)self) + 0x44) = (float)param_1;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetPrio(0x2e7644UL, (void *)static_cast<undefined8 (*)(StInfoSSAE *, int)>(&CSprSSBP_StInfoSSAE_SetPrio));
