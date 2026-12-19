#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// loadCloudData @ 0x3f12cc

/* fine_lib_Lib_DeviceSystem_loadCloudData(char const*) */

undefined8 fine_lib_Lib_DeviceSystem_loadCloudData(char *param_1)

{
  *(uint32_t *)&DAT_00c1e3bc = (uint32_t)(0xffffffff);
  fine_lib_GooglePlayGamesManager_SavedGamesReadCallBack();
  return 0;
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_loadCloudData(0x2f12ccUL, (void *)static_cast<undefined8 (*)(char *)>(&fine_lib_Lib_DeviceSystem_loadCloudData));
