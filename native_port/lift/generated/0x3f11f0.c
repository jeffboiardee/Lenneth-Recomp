#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// isExistDangerSpace @ 0x3f11f0

/* fine_lib_Lib_DeviceSystem_isExistDangerSpace() */

undefined8 fine_lib_Lib_DeviceSystem_isExistDangerSpace(void)

{
  return 0;
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_isExistDangerSpace(0x2f11f0UL, (void *)static_cast<undefined8 (*)()>(&fine_lib_Lib_DeviceSystem_isExistDangerSpace));
