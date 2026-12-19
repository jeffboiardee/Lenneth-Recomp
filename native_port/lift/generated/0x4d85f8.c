#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// vpMain @ 0x4d85f8

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* vpMain() */

extern "C" void xpInitSPAD(undefined8 param_1);
extern "C" void remain(int param_1);

extern "C" undefined8 vpMain(void)

{
  xpInitSPAD(lift_load(&PTR_g_scrachpad_memory_00bc0ae0, 0, 8));
  xpLibgpu_Init();
  remain(0);
  return 0;
}


static lift_fn_register lift_reg_vpMain(0x3d85f8UL, (void *)static_cast<undefined8 (*)()>(&vpMain));
