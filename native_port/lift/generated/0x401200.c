#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Init @ 0x401200

/* fine_lib_Lib_GameCenterManager_Init() */

void __thiscall fine_lib_Lib_GameCenterManager_Init(Lib_GameCenterManager *self)

{
  fine_lib_Lib_GameCenterManager_LoadGameCenterData(self);
  GooglePlayGamesManager_GooglePlayGamesInit();
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_GameCenterManager_Init(0x301200UL, (void *)static_cast<void (*)(Lib_GameCenterManager *)>(&fine_lib_Lib_GameCenterManager_Init));
