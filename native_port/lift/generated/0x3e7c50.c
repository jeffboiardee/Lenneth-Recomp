#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetARGB @ 0x3e7c50

/* CSprSSBP_StInfoSSAE_SetARGB(int, int) */

void __thiscall CSprSSBP_StInfoSSAE_SetARGB(StInfoSSAE *self,int param_1,int param_2)

{
  if ((uint)param_1 < *(uint *)(((unsigned char *)self) + 0x30d0)) {
    if (*(FLabel **)(((unsigned char *)self) + (long)param_1 * 0x50 + 0x8d8) != (FLabel *)0x0) {
      FLabel_setAlpha(*(FLabel **)(((unsigned char *)self) + (long)param_1 * 0x50 + 0x8d8),(uint)param_2 >> 0x18);
      FLabel_setColor(*(FLabel **)(((unsigned char *)self) + (long)param_1 * 0x50 + 0x8d8),
                       (uint)param_2 >> 0x10 & 0xff,(uint)param_2 >> 8 & 0xff,param_2 & 0xff);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetARGB(0x2e7c50UL, (void *)static_cast<void (*)(StInfoSSAE *, int, int)>(&CSprSSBP_StInfoSSAE_SetARGB));
