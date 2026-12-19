#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// checkCloudData @ 0x3f1318

/* fine_lib_Lib_DeviceSystem_checkCloudData() */

undefined4 fine_lib_Lib_DeviceSystem_checkCloudData(void)

{
  return (*(int32_t *)&DAT_00c1e3bc);
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_checkCloudData(0x2f1318UL, (void *)static_cast<undefined4 (*)()>(&fine_lib_Lib_DeviceSystem_checkCloudData));
