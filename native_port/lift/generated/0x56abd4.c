#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitControllData @ 0x56abd4

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* InitControllData() */

void InitControllData(void)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_Ctrl2_00bc5258, 0, 8);
  *(undefined8 *)lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8) = 0;
  *(undefined8 *)(puVar2 + 8) = 0;
  *(undefined8 *)(puVar2 + 0x10) = 0;
  *(undefined8 *)(puVar1 + 8) = 0;
  *(undefined8 *)(puVar1 + 0x10) = 0;
  *(undefined8 *)puVar1 = 0;
  xpLibpad_SetPadRepeatTime('\x14');
  xpLibpad_SetReadPad(0);
  xpLibpad_SetCalibration(0,0,0,0,0,0x20);
  xpLibpad_SetAnalogMax(0,0x50,0x50,0x50,0x50);
  return;
}


static lift_fn_register lift_reg_InitControllData(0x46abd4UL, (void *)static_cast<void (*)()>(&InitControllData));
