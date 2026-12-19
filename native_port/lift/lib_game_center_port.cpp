#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of fine_lib::Lib_GameCenterManager::CheckNotSendAchievementList() (ELF 0x301cb0; generated/0x401cb0.c is
// pending: it does not compile). The original returns at once unless GooglePlayGamesManager::isSignInConnect() is
// positive, and only then re-sends unsent achievements through the Google Play Games JNI bridge. The host build has
// no Google Play Games sign-in, so this is the not-signed-in path: nothing to do.
void fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList(Lib_GameCenterManager *) {}

static lift_fn_register lift_reg_game_center_check_not_send(
    0x301cb0UL,
    reinterpret_cast<void *>(static_cast<void (*)(Lib_GameCenterManager *)>(
        &fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList)));
