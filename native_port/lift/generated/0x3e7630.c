#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetFrame @ 0x3e7630

/* CSprSSBP_StInfoSSAE_SetFrame(int) */

undefined8 __thiscall CSprSSBP_StInfoSSAE_SetFrame(StInfoSSAE *self,int param_1)

{
  *(float *)(((unsigned char *)self) + 0x98) = (float)param_1;
  return 1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetFrame(0x2e7630UL, (void *)static_cast<undefined8 (*)(StInfoSSAE *, int)>(&CSprSSBP_StInfoSSAE_SetFrame));
