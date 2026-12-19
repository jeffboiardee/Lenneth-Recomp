#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_SceneManasger_GetGameTime @ 0x3dffb0

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Lib_SceneManasger_GetGameTime() */

long Lib_SceneManasger_GetGameTime(void)

{
  long lVar1;
  
  lVar1 = (decltype(lVar1))ElapsedTimeManager_nowRawTime();
  lVar1 = (lVar1 - (*(int64_t *)&DAT_00c1e2e0)) / 1000000 + *(ulong *)(*(int32_t *)&DAT_00c1c014);
  if (0x36ee7e < lVar1) {
    lVar1 = 3599999;
  }
  return lVar1;
}


static lift_fn_register lift_reg_Lib_SceneManasger_GetGameTime(0x2dffb0UL, (void *)static_cast<long (*)()>(&Lib_SceneManasger_GetGameTime));
