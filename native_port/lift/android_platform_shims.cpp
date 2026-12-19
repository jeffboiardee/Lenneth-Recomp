#include <cstdio>
#include <cstdlib>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Host platform shims for the fine_lib Android layer used by the boot flow (DownloadScene::update).
//
// On Android these call static methods of org.cocos2dx.cpp.AppActivity through JniHelper, and Java reports results
// back asynchronously via Java_org_cocos2dx_cpp_AppActivity_getActivityStringResultCode, which writes flags into the
// Lib_DeviceSystem state block (GOT slot 0xac4ec0): [0] OBB mounted, [1] OBB mount error, [2]/[4] permission result
// arrived/value, [9]/[0xc] license check pending/result (1 = OK), [0x10] mount wait counter.
//
// There is no Java side on the host, so each shim performs the host equivalent synchronously and writes the same
// flags the Java callback would. Semantics: storage permission granted, the game data (OBB contents) is present
// under VALKYRIE_ASSET_ROOT, the license check passes, and the device is offline (no update check, no DLC recovery).

namespace {

constexpr unsigned long kDeviceStateSlot = 0xac4ec0;

unsigned char *device_state() {
    auto *state = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(kDeviceStateSlot), 0, 8));
    if (state == nullptr) {
        std::fprintf(stderr, "android_platform_shims: Lib_DeviceSystem state slot 0x%lx is empty\n", kDeviceStateSlot);
        std::abort();
    }
    return state;
}

// fine_lib::AndroidManager::isPermissionCheck (ELF 0x2ef914): AppActivity.checkPermission().
unsigned long android_is_permission_check() { return 1; }

// fine_lib::AndroidManager::isObbCheckExist (ELF 0x2efad8): AppActivity.isObbCheckExist().
unsigned long android_is_obb_check_exist() { return 1; }

// fine_lib::AndroidManager::setObbMount (ELF 0x2efbf0): AppActivity.setObbMount(), whose completion callback posts
// "OBB_MOUNT_REQUEST_CODE". The asset shim already serves the OBB contents, so the mount completes immediately.
void android_set_obb_mount() {
    unsigned char *state = device_state();
    *reinterpret_cast<int *>(state + 0x10) = 0;
    state[0] = 1;
}

// fine_lib::Lib_DeviceSystem::lvlCheck (ELF 0x2f1450): AppActivity.appPCheckStart(), whose callback posts the
// 3-character success code that stores 1 at +0xc and clears the pending byte at +9.
void device_lvl_check() {
    unsigned char *state = device_state();
    *reinterpret_cast<int *>(state + 0xc) = 1;
    state[9] = 0;
}

// fine_lib::Lib_DeviceSystem::isNetworkConnect(char const*) (ELF 0x2f1154): AppActivity.isNetworkConnect().
unsigned long device_is_network_connect(const char *) { return 0; }

// fine_lib::GooglePlayGamesManager::GooglePlayGamesInit (ELF 0x2f00a0) and GooglePlayGamesSignIn (ELF 0x2f0130):
// Google Play Games is unavailable on the host; the sign-in callback never fires, as on a device without Play services.
void google_play_games_init() {}
void google_play_games_sign_in() {}

// The rest of fine_lib::GooglePlayGamesManager (ELF 0x2f01b0..0x2f0730) wraps static AppActivity methods (JNI) for
// Google Play Games: sign-in state, achievements and Saved Games (cloud saves). The desktop build has no Play Games
// service, so the player is never signed in: isSignInConnect reports 0, the UI calls show nothing, and the
// achievement list / cloud save requests return without a result (as when the service is unavailable on a device).
unsigned long google_play_games_is_sign_in_connect() { return 0; }
void google_play_games_noop() {}

// fine_lib::Lib_DeviceSystem::isBatteyCharge (ELF 0x2f13b8) and getBatteryPow (ELF 0x2f1324): AppActivity battery
// queries (JNI). The host reports a full battery that is not charging, so the frame's battery gauge reads 100%.
unsigned long device_is_battery_charge() { return 0; }
unsigned long device_get_battery_pow() { return 100; }

}  // namespace

static lift_fn_register lift_reg_android_is_permission_check(0x2ef914UL, reinterpret_cast<void *>(&android_is_permission_check));
static lift_fn_register lift_reg_android_is_obb_check_exist(0x2efad8UL, reinterpret_cast<void *>(&android_is_obb_check_exist));
static lift_fn_register lift_reg_android_set_obb_mount(0x2efbf0UL, reinterpret_cast<void *>(&android_set_obb_mount));
static lift_fn_register lift_reg_device_lvl_check(0x2f1450UL, reinterpret_cast<void *>(&device_lvl_check));
static lift_fn_register lift_reg_device_is_network_connect(0x2f1154UL, reinterpret_cast<void *>(&device_is_network_connect));
static lift_fn_register lift_reg_google_play_games_init(0x2f00a0UL, reinterpret_cast<void *>(&google_play_games_init));
static lift_fn_register lift_reg_google_play_games_sign_in(0x2f0130UL, reinterpret_cast<void *>(&google_play_games_sign_in));
static lift_fn_register lift_reg_google_play_games_sign_out(0x2f01b0UL, reinterpret_cast<void *>(&google_play_games_noop));
static lift_fn_register lift_reg_google_play_games_is_sign_in_connect(0x2f0230UL, reinterpret_cast<void *>(&google_play_games_is_sign_in_connect));
static lift_fn_register lift_reg_google_play_games_show_achievement(0x2f02c4UL, reinterpret_cast<void *>(&google_play_games_noop));
static lift_fn_register lift_reg_google_play_games_show_achievement_unlock(0x2f035cUL, reinterpret_cast<void *>(&google_play_games_noop));
static lift_fn_register lift_reg_google_play_games_get_achievement_list(0x2f0408UL, reinterpret_cast<void *>(&google_play_games_noop));
static lift_fn_register lift_reg_saved_games_ui_show(0x2f05c0UL, reinterpret_cast<void *>(&google_play_games_noop));
static lift_fn_register lift_reg_saved_games_write_call_back(0x2f0640UL, reinterpret_cast<void *>(&google_play_games_noop));
static lift_fn_register lift_reg_saved_games_read_call_back(0x2f0730UL, reinterpret_cast<void *>(&google_play_games_noop));
static lift_fn_register lift_reg_device_is_battery_charge(0x2f13b8UL, reinterpret_cast<void *>(&device_is_battery_charge));
static lift_fn_register lift_reg_device_get_battery_pow(0x2f1324UL, reinterpret_cast<void *>(&device_get_battery_pow));
