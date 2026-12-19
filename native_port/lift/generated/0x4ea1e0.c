#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetCalibration @ 0x4ea1e0

/* xpLibpad_SetCalibration(int, int, int, int, int, int) */

void xpLibpad_SetCalibration(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  if (param_1 == 0) {
    *(uint32_t *)&DAT_00c25f54 = (uint32_t)(param_2);
    *(uint32_t *)&DAT_00c25f58 = (uint32_t)(param_3);
    *(uint32_t *)&DAT_00c25f5c = (uint32_t)(param_4);
    *(uint32_t *)&DAT_00c25f60 = (uint32_t)(param_5);
    DAT_00c25f50 = (char)param_6;
    return;
  }
  return;
}


static lift_fn_register lift_reg_xpLibpad_SetCalibration(0x3ea1e0UL, (void *)static_cast<void (*)(int, int, int, int, int, int)>(&xpLibpad_SetCalibration));
