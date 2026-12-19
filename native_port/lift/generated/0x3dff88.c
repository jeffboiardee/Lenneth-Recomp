#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Lib_SceneManasger_SetTargetGameTime @ 0x3dff88

/* Lib_SceneManasger_SetTargetGameTime(unsigned int) */

void Lib_SceneManasger_SetTargetGameTime(uint param_1)

{
  *(uint32_t *)&DAT_00c1c014 = (uint32_t)(param_1);
  return;
}


static lift_fn_register lift_reg_Lib_SceneManasger_SetTargetGameTime(0x2dff88UL, (void *)static_cast<void (*)(uint)>(&Lib_SceneManasger_SetTargetGameTime));
