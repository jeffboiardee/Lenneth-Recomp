#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// saveCloudData @ 0x3f12b4

/* fine_lib_Lib_DeviceSystem_saveCloudData(char const*, char*, int) */

void fine_lib_Lib_DeviceSystem_saveCloudData(char *param_1,char *param_2,int param_3)

{
  *(uint32_t *)&DAT_00c1e3bc = (uint32_t)(0xffffffff);
  fine_lib_GooglePlayGamesManager_SavedGamesWriteCallBack((uchar *)param_2,param_3);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_DeviceSystem_saveCloudData(0x2f12b4UL, (void *)static_cast<void (*)(char *, char *, int)>(&fine_lib_Lib_DeviceSystem_saveCloudData));
