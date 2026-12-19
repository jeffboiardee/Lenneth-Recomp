#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// StopSE @ 0x5c75a8

/* CSoundDriver_StopSE(unsigned int) */

void __thiscall CSoundDriver_StopSE(CSoundDriver *self,uint param_1)

{
  if (param_1 - 1 < 7) {
    if (*(int *)(((unsigned char *)self) + (ulong)param_1 * 0x48 + 0xf4) != -1) {
      pspSasStop();
      *(int *)(((unsigned char *)self) + (ulong)param_1 * 0x48 + 0xf4) = -1;
    }
  }
  return;
}


static lift_fn_register lift_reg_CSoundDriver_StopSE(0x4c75a8UL, (void *)static_cast<void (*)(CSoundDriver *, uint)>(&CSoundDriver_StopSE));
