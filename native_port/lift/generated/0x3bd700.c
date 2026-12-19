#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3bd700 @ 0x3bd700

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void thunk_0x3bd700(void)

{
  lift_icall((void *)&PTR_getApkPath_00bb2410);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bd700(0x2bd700UL, (void *)static_cast<void (*)()>(&thunk_0x3bd700));
