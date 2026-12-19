#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_GameManager_isModeIPhoneX @ 0x3df6b4

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Lib_GameManager_isModeIPhoneX() */

undefined1 Lib_GameManager_isModeIPhoneX(void)

{
  return (*(unsigned char *)lift_load(&PTR_s_modeIPhoneX_00bc0f90, 0, 8));
}


static lift_fn_register lift_reg_Lib_GameManager_isModeIPhoneX(0x2df6b4UL, (void *)static_cast<undefined1 (*)()>(&Lib_GameManager_isModeIPhoneX));
