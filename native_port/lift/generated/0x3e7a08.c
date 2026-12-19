#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetFontLabel @ 0x3e7a08

/* CSprSSBP_StInfoSSAE_GetFontLabel(int) */

StInfoSSAE * __thiscall CSprSSBP_StInfoSSAE_GetFontLabel(StInfoSSAE *self,int param_1)

{
  StInfoSSAE *pSVar1;
  
  pSVar1 = (StInfoSSAE *)(((unsigned char *)self) + (long)param_1 * 0x50 + 0x8d0);
  if (*(uint *)(((unsigned char *)self) + 0x30d0) <= (uint)param_1) {
    pSVar1 = (StInfoSSAE *)0x0;
  }
  return pSVar1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_GetFontLabel(0x2e7a08UL, (void *)static_cast<StInfoSSAE * (*)(StInfoSSAE *, int)>(&CSprSSBP_StInfoSSAE_GetFontLabel));
