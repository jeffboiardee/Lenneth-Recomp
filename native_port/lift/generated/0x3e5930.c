#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetGroup @ 0x3e5930

/* CSprSSBP_StInfoSSAE_SetGroup(int) */

uint __thiscall CSprSSBP_StInfoSSAE_SetGroup(StInfoSSAE *self,int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 & (param_1 >> 0x1f ^ 0xffffffffU);
  *(uint *)(((unsigned char *)self) + 0x30d4) = uVar1;
  return uVar1;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetGroup(0x2e5930UL, (void *)static_cast<uint (*)(StInfoSSAE *, int)>(&CSprSSBP_StInfoSSAE_SetGroup));
