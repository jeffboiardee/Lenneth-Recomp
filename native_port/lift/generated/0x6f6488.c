#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getApkPath @ 0x6f6488

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* getApkPath() */

undefined * getApkPath(void)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)(*(undefined **)((*(unsigned char **)&PTR_g_apkPath_00bc5b88) + 0x10));
  if ((*(unsigned char *)lift_load(&PTR_g_apkPath_00bc5b88, 0, 8) & 1) == 0) {
    puVar1 = (*(unsigned char **)&PTR_g_apkPath_00bc5b88) + 1;
  }
  return puVar1;
}


static lift_fn_register lift_reg_getApkPath(0x5f6488UL, (void *)static_cast<undefined * (*)()>(&getApkPath));
