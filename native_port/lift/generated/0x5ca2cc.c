#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_005ca0dc(undefined4 *param_1);
// pspSasSetVolume @ 0x5ca2cc

void pspSasSetVolume(uint param_1)

{
  if ((&DAT_00d50ba8)[(ulong)(param_1 & 0xff) * 0xc] == (int)param_1 >> 8) {
    FUN_005ca0dc((undefined4 *)(&DAT_00d50b80 + (ulong)(param_1 & 0xff) * 0xc));
    return;
  }
  return;
}


static lift_fn_register lift_reg_pspSasSetVolume(0x4ca2ccUL, (void *)static_cast<void (*)(uint)>(&pspSasSetVolume));
