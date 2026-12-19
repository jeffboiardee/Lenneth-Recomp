#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetAnalogMax @ 0x4ea214

/* xpLibpad_SetAnalogMax(int, int, int, int, int) */

void xpLibpad_SetAnalogMax(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  if (param_1 == 0) {
    DAT_00c25f64 = (char)param_2;
    DAT_00c25f68 = (char)param_3;
    DAT_00c25f6c = (char)param_4;
    DAT_00c25f70 = (char)param_5;
    return;
  }
  return;
}


static lift_fn_register lift_reg_xpLibpad_SetAnalogMax(0x3ea214UL, (void *)static_cast<void (*)(int, int, int, int, int)>(&xpLibpad_SetAnalogMax));
