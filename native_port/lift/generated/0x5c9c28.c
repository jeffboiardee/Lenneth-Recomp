#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pspSasStop @ 0x5c9c28

void pspSasStop(uint param_1)

{
  if (((&DAT_00d50ba8)[(ulong)(param_1 & 0xff) * 0xc] == (int)param_1 >> 8) &&
     ((&DAT_00d50b98)[(ulong)(param_1 & 0xff) * 0xc] != 0)) {
    (&DAT_00d50b98)[(ulong)(param_1 & 0xff) * 0xc] = 3;
    Lib_SCRISoundManager_stopSEGame();
    return;
  }
  return;
}


static lift_fn_register lift_reg_pspSasStop(0x4c9c28UL, (void *)static_cast<void (*)(uint)>(&pspSasStop));
