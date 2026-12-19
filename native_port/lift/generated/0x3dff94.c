#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_SceneManasger_RestartGameTime @ 0x3dff94

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* Lib_SceneManasger_RestartGameTime() */

void Lib_SceneManasger_RestartGameTime(void)

{
  *(uint64_t *)&DAT_00c1e2e0 = (uint64_t)(ElapsedTimeManager_nowRawTime());
  return;
}


static lift_fn_register lift_reg_Lib_SceneManasger_RestartGameTime(0x2dff94UL, (void *)static_cast<void (*)()>(&Lib_SceneManasger_RestartGameTime));
