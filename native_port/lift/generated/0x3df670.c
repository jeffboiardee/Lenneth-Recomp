#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initModeIPhoneX @ 0x3df670

/* Lib_GameManager_initModeIPhoneX() */

void Lib_GameManager_initModeIPhoneX(void)

{
  byte bVar1;
  
  bVar1 = fine_lib_Lib_DeviceSystem_isExistDangerSpace();
  (*(unsigned char *)lift_load(&PTR_s_modeIPhoneX_00bc0f90, 0, 8)) = bVar1 & 1;
  return;
}


static lift_fn_register lift_reg_Lib_GameManager_initModeIPhoneX(0x2df670UL, (void *)static_cast<void (*)()>(&Lib_GameManager_initModeIPhoneX));
