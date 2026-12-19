#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CTCFWin_SetTitleFlag @ 0x5030c8

/* CTCFWin_SetTitleFlag(bool) */

void CTCFWin_SetTitleFlag(bool param_1)

{
  DAT_00d47d08 = param_1;
  return;
}


static lift_fn_register lift_reg_CTCFWin_SetTitleFlag(0x4030c8UL, (void *)static_cast<void (*)(bool)>(&CTCFWin_SetTitleFlag));
