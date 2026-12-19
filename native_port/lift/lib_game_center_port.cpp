#include <cstdio>
#include <cstdlib>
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

// fine_lib::Lib_GameCenterManager::SetAchievementID(char const*) (ELF 0x30152c). The original adds the ID to the
// not-yet-sent achievement list (unless already there), saves that list to the GameCenter data file
// (SaveGameCenterData), and, when signed in, unlocks it through the Google Play Games JNI bridge. The host has no
// Google Play Games, so this only logs the achievement (VALKYRIE_TRACE_ACHIEVEMENTS=1). Divergence: the pending list
// and its save file are not kept.
namespace {

void game_center_set_achievement_id(void *, const char *id) {
    static const bool trace = std::getenv("VALKYRIE_TRACE_ACHIEVEMENTS") != nullptr;
    if (trace) {
        std::fprintf(stderr, "achievement: %s\n", id != nullptr ? id : "(null)");
    }
}

}  // namespace

static lift_fn_register lift_reg_game_center_set_achievement_id(
    0x30152cUL, reinterpret_cast<void *>(&game_center_set_achievement_id));
