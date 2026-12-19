#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCloudData @ 0x3f12fc

/* fine_lib_Lib_DeviceSystem_getCloudData(char const*) */

undefined8 fine_lib_Lib_DeviceSystem_getCloudData(char *param_1)

{
  return (*(int64_t *)&DAT_00c1e3b0);
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_getCloudData(0x2f12fcUL, (void *)static_cast<undefined8 (*)(char *)>(&fine_lib_Lib_DeviceSystem_getCloudData));
