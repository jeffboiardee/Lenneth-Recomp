#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setStartFrame @ 0x4069e0

/* ss_Player_setStartFrame(int) */

void __thiscall ss_Player_setStartFrame(Player *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x17c0) = param_1;
  if ((int)*(float *)(((unsigned char *)self) + 0x544) < param_1) {
    *(float *)(((unsigned char *)self) + 0x544) = (float)param_1;
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setStartFrame(0x3069e0UL, (void *)static_cast<void (*)(Player *, int)>(&ss_Player_setStartFrame));
