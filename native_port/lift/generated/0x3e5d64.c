#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BindTouch @ 0x3e5d64

/* CSprSSBP_StInfoSSAE_BindTouch(int, int, int, int) */

void __thiscall
CSprSSBP_StInfoSSAE_BindTouch(StInfoSSAE *self,int param_1,int param_2,int param_3,int param_4)

{
  *(float *)(((unsigned char *)self) + 0x70) = (float)param_1;
  *(float *)(((unsigned char *)self) + 0x74) = (float)param_2;
  *(undefined2 *)(((unsigned char *)self) + 5) = 0x101;
  *(float *)(((unsigned char *)self) + 0x7c) = (float)param_3;
  *(float *)(((unsigned char *)self) + 0x80) = (float)param_4;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0;
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_BindTouch(0x2e5d64UL, (void *)static_cast<void (*)(StInfoSSAE *, int, int, int, int)>(&CSprSSBP_StInfoSSAE_BindTouch));
