#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCloudDataSize @ 0x3f12f0

/* fine_lib_Lib_DeviceSystem_getCloudDataSize() */

undefined4 fine_lib_Lib_DeviceSystem_getCloudDataSize(void)

{
  return (*(int32_t *)&DAT_00c1e3b8);
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_getCloudDataSize(0x2f12f0UL, (void *)static_cast<undefined4 (*)()>(&fine_lib_Lib_DeviceSystem_getCloudDataSize));
