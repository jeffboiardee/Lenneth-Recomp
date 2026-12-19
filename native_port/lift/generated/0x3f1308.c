#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initCloudState @ 0x3f1308

/* fine_lib_Lib_DeviceSystem_initCloudState() */

extern "C" void fine_lib_Lib_DeviceSystem_initCloudState(void)

{
  *(uint32_t *)&DAT_00c1e3bc = (uint32_t)(0xffffffff);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_initCloudState(0x2f1308UL, (void *)static_cast<void (*)()>(&fine_lib_Lib_DeviceSystem_initCloudState));
