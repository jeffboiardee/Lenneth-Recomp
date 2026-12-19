#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetOffsetUV @ 0x3e7f20

/* CSprSSBP_StInfoSSAE_SetOffsetUV(int, float, float) */

void __thiscall
CSprSSBP_StInfoSSAE_SetOffsetUV(StInfoSSAE *self,int param_1,float param_2,float param_3)

{
  *(float *)(((unsigned char *)self) + 0x88) = param_2;
  *(float *)(((unsigned char *)self) + 0x8c) = param_3;
  if (*(int *)(((unsigned char *)self) + 0x4c8) + -1 <= param_1) {
    param_1 = 0;
  }
  *(float *)(((unsigned char *)self) + 0x90) = (float)param_1;
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetOffsetUV(0x2e7f20UL, (void *)static_cast<void (*)(StInfoSSAE *, int, float, float)>(&CSprSSBP_StInfoSSAE_SetOffsetUV));
