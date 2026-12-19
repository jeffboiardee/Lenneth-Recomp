#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pspAt3SetVolume @ 0x5c9690

/* pspAt3SetVolume(int, int, int) */

void pspAt3SetVolume(int param_1,int param_2,int param_3)

{
  if ((uint)param_1 < 4) {
    (&DAT_00d5092c)[(long)param_1 * 0x2e] = param_2;
    (&DAT_00d50930)[(long)param_1 * 0x2e] = param_3;
  }
  return;
}


static lift_fn_register lift_reg_pspAt3SetVolume(0x4c9690UL, (void *)static_cast<void (*)(int, int, int)>(&pspAt3SetVolume));
