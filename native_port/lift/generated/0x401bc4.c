#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ShowAchievementList @ 0x401bc4

/* fine_lib_Lib_GameCenterManager_ShowAchievementList() */

extern "C" void fine_lib_Lib_GameCenterManager_ShowAchievementList(void)

{
  int iVar1;
  
  iVar1 = fine_lib_GooglePlayGamesManager_isSignInConnect();
  if (iVar1 < 1) {
    return;
  }
  fine_lib_GooglePlayGamesManager_GooglePlayGamesShowAchievement();
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_GameCenterManager_ShowAchievementList(0x301bc4UL, (void *)static_cast<void (*)()>(&fine_lib_Lib_GameCenterManager_ShowAchievementList));
