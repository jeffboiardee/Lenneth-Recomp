#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

extern "C" void *lift_new(unsigned long);
extern "C" void lift_delete(void *);

// Hand port of DownloadScene::update(float), ELF 0x31f8ac (decompile analysis/input_decomp/0x41f8ac.c).
//
// The boot state machine (46 states) is ported along the path a device takes with storage permission granted, the
// game data present, a passing license check, and no network: splash (0-4) -> 5 -> 6 -> 0xd (Game Center) -> 0x15/0x16
// (license) -> 0xe (network) -> 0x1a -> 0x1b -> 0x1c (OBB present, mount) -> 0x26/0x27 ("Now Loading" dialog) -> 0x28
// (save system data, add bootpspScene and AppMain, remove self). The platform decisions come from the host shims in
// android_platform_shims.cpp. The permission-denied, authentication-failed, update, download, and quit-dialog states
// (7-0xc, 0xf-0x14, 0x17-0x19, 0x1d-0x25, 0x29-0x2d) are not on that path and abort with their state number.
// Callees are reached by vaddr through lift_fcall, so an unported callee aborts at its own address.

namespace {

constexpr unsigned long kStateCount = 0x2e;

constexpr unsigned long kCVPSlot = 0xac0c98;
constexpr unsigned long kCVPSize = 0xa68;

// Field accessor for DownloadScene members at the offsets used by the binary.
template <typename T>
T &field(void *self, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(self) + off);
}

// Reads a float through a data slot that holds a host pointer to the float.
float float_global(unsigned long slot_vaddr) {
    return *reinterpret_cast<const float *>(lift_load(&LIFT_DATA_AT(slot_vaddr), 0, 8));
}

// Returns (uint8)(int)(value * 255.0f), the opacity conversion the binary applies to the fade floats.
unsigned char fade_to_opacity(float value) {
    return static_cast<unsigned char>(static_cast<int>(value * 255.0f));
}

// Shared tail: applies the fade values to the two sprites when they exist.
void apply_fades(void *self) {
    void *sprite1 = field<void *>(self, 0x30);
    if (sprite1 != nullptr) {
        lift_fcall(0x3a90bcUL, sprite1, fade_to_opacity(field<float>(self, 0x5c)));
    }
    void *sprite2 = field<void *>(self, 0x38);
    if (sprite2 != nullptr) {
        lift_fcall(0x3a90bcUL, sprite2, fade_to_opacity(field<float>(self, 0x64)));
    }
}

constexpr unsigned long kFSpriteSetOpacity = 0x3a90bcUL;
constexpr unsigned long kFSpriteDtor = 0x3a8da0UL;
constexpr unsigned long kCVPDataBaseCtor = 0x3215d8UL;
constexpr unsigned long kCVPSetBackGroundColor = 0x322b28UL;
constexpr unsigned long kCVPCreateLoadLogo = 0x322974UL;
constexpr unsigned long kGameManagerInitModeIPhoneX = 0x2df670UL;
constexpr unsigned long kGameManagerSetGameViewMode = 0x2df480UL;
constexpr unsigned long kAndroidIsPermissionCheck = 0x2ef914UL;
constexpr unsigned long kAndroidIsObbCheckExist = 0x2efad8UL;
constexpr unsigned long kAndroidSetObbMount = 0x2efbf0UL;
constexpr unsigned long kGameCenterInit = 0x301200UL;
constexpr unsigned long kGameCenterLogin = 0x30150cUL;
constexpr unsigned long kDeviceLvlCheck = 0x2f1450UL;
constexpr unsigned long kDeviceIsNetworkConnect = 0x2f1154UL;
constexpr unsigned long kConnectProtGetInstance = 0x2f35f4UL;
constexpr unsigned long kCommonDialogCtor = 0x3bbfd8UL;
constexpr unsigned long kCommonDialogDtor = 0x3bc104UL;
constexpr unsigned long kCommonDialogNoCreateDialogBack = 0x3bdefcUL;
constexpr unsigned long kCommonDialogCreateLittleLine1LoadButton = 0x3be250UL;
constexpr unsigned long kCommonDialogUpdate = 0x3bc3acUL;
constexpr unsigned long kCommonDialogClose = 0x3bc36cUL;
constexpr unsigned long kCommonDialogIsFullClose = 0x3b9668UL;
constexpr unsigned long kSystemDataSave = 0x324648UL;
constexpr unsigned long kStSaveDataCtor = 0x2e2f4cUL;
constexpr unsigned long kBootpspSceneCtor = 0x318ce4UL;
constexpr unsigned long kAppMainCtor = 0x316634UL;
constexpr unsigned long kTaskManagerAddScene = 0x2dfd58UL;

// GOT slots (raw vaddrs) whose values are the objects the decompile names PTR_*.
constexpr unsigned long kMessWinSlot = 0xac2008;        // CommonDialog *pc_messWin
constexpr unsigned long kGameLayerSlot = 0xac4868;      // s_game_layer; the Node is at +0x10
constexpr unsigned long kDeviceStateSlot = 0xac4ec0;    // Lib_DeviceSystem state block
constexpr unsigned long kGameCenterSlot = 0xac59b8;     // Lib_GameCenterManager singleton (0x428 bytes)
constexpr unsigned long kGameCenterGuardSlot = 0xac3b70;
constexpr unsigned long kSaveDataSlot = 0xac5e48;       // CVPSystemData::StSaveData *s_pInstance
constexpr unsigned long kStSaveDataSize = 0x594;
constexpr unsigned long kCommonDialogSize = 0x2f0;

unsigned char *slot_object(unsigned long slot) {
    return reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(slot), 0, 8));
}

void *cvp_database() {
    void *cvp = reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(kCVPSlot), 0, 8));
    if (cvp == nullptr) {
        cvp = ::operator new(kCVPSize);
        lift_fcall(kCVPDataBaseCtor, cvp);
        lift_store(&LIFT_DATA_AT(kCVPSlot), reinterpret_cast<uint64_t>(cvp));
    }
    return cvp;
}

void **mess_win_slot() { return reinterpret_cast<void **>(slot_object(kMessWinSlot)); }

void *game_layer_node() { return *reinterpret_cast<void **>(slot_object(kGameLayerSlot) + 0x10); }

void delete_mess_win() {
    void *win = *mess_win_slot();
    if (win != nullptr) {
        lift_fcall(kCommonDialogDtor, win);
        lift_delete(win);
    }
    *mess_win_slot() = nullptr;
}

// CommonDialog(Node *parent, 640, 360, 600, 400, tag, false, nullptr, 0) into pc_messWin.
void *new_mess_win(unsigned int tag) {
    void *win = lift_new(kCommonDialogSize);
    lift_fcall(kCommonDialogCtor, win, game_layer_node(), 640.0f, 360.0f, 600.0f, 400.0f, tag, false,
               static_cast<void *>(nullptr), 0);
    *mess_win_slot() = win;
    return win;
}

void delete_fsprite(void *self, unsigned long off) {
    void *sprite = field<void *>(self, off);
    if (sprite != nullptr) {
        lift_fcall(kFSpriteDtor, sprite);
        lift_delete(sprite);
    }
    field<void *>(self, off) = nullptr;
}

// Fade step shared by states 1-3: value += (target - value) / 30 + step.
bool fade_step(float &value, float target, float step) {
    value = value + (target - value) / 30.0f + step;
    return step > 0.0f ? value >= 1.0f : value <= 0.0f;
}

// State 0: builds the CVPDataBase singleton and the two title sprites, then moves to the fade-in state.
void state_title_start(void *self) {
    void *cvp = cvp_database();
    lift_fcall(0x322a7cUL, cvp);

    field<void *>(self, 0x30) = reinterpret_cast<void *>(
        lift_fcall(0x31f798UL, self, reinterpret_cast<const char *>(&LIFT_DATA_AT(0x8cab14UL)), 0x30000000));
    field<void *>(self, 0x38) = reinterpret_cast<void *>(
        lift_fcall(0x31f798UL, self, reinterpret_cast<const char *>(&LIFT_DATA_AT(0x8cab25UL)), 0x30000002));

    lift_fcall(kCVPSetBackGroundColor, cvp_database(), 0, 0, 0);

    field<uint32_t>(self, 0x58) = 0;
    field<float>(self, 0x5c) = 0.0f;
    field<float>(self, 0x60) = 0.0f;
    field<float>(self, 0x64) = 0.0f;
    field<int>(self, 0x70) = 1;
}

// States 1 and 2: fade a sprite in, hold ~3 seconds or until a trigger, then move on.
void state_fade_in(void *self, unsigned long fade_off, int hold_frames, int next_state) {
    float &f = field<float>(self, fade_off);
    if (fade_step(f, 1.0f, 0.01f)) {
        f = 1.0f;
        field<int>(self, 0x58) += 1;
    }
    const int held = field<int>(self, 0x58);
    if (held < hold_frames && (lift_fcall(0x2ee924UL, -1) & 0xff) == 0) {
        return;
    }
    f = 1.0f;
    field<int>(self, 0x58) = 0;
    lift_fcall(kFSpriteSetOpacity, field<void *>(self, 0x38), static_cast<unsigned char>(255));
    field<int>(self, 0x58) = 0;
    field<int>(self, 0x70) = next_state;
}

// State 3: fades the second sprite in, then switches to the white load screen and creates the load logo.
void state_second_logo(void *self) {
    float &f = field<float>(self, 0x64);
    if (fade_step(f, 1.0f, 0.01f)) {
        f = 1.0f;
        field<int>(self, 0x58) += 1;
    }
    if (field<int>(self, 0x58) <= 0xb4 && (lift_fcall(0x2ee924UL, -1) & 0xff) == 0) {
        return;
    }
    f = 1.0f;
    field<int>(self, 0x58) = 0;
    lift_fcall(kFSpriteSetOpacity, field<void *>(self, 0x38), static_cast<unsigned char>(255));
    field<float>(self, 0x5c) = 0.0f;
    field<float>(self, 0x60) = 0.0f;
    lift_fcall(kCVPSetBackGroundColor, cvp_database(), 0xff, 0xff, 0xff);
    lift_fcall(kGameManagerInitModeIPhoneX);
    lift_fcall(kGameManagerSetGameViewMode, 1);
    cvp_database();
    lift_fcall(kCVPCreateLoadLogo);
    field<int>(self, 0x70) = 4;
}

// State 4: fades the second sprite out, then frees both sprites.
bool state_fade_out(void *self) {
    float &f = field<float>(self, 0x64);
    if (fade_step(f, 0.0f, -0.01f)) {
        f = 0.0f;
        field<int>(self, 0x58) += 1;
    }
    if (field<int>(self, 0x58) < 0x3d) {
        return true;
    }
    delete_fsprite(self, 0x30);
    delete_fsprite(self, 0x38);
    field<int>(self, 0x58) = 0;
    field<int>(self, 0x70) = 5;
    return true;
}

// State 0xd: constructs the Lib_GameCenterManager function-local static (memset of 0x420 bytes after the vtable) and
// runs Init and Login.
void state_game_center(void *self) {
    unsigned char *guard = slot_object(kGameCenterGuardSlot);
    unsigned char *manager = slot_object(kGameCenterSlot);
    if ((guard[0] & 1) == 0) {
        std::memset(manager + 8, 0, 0x420);
        guard[0] = 1;
    }
    lift_fcall(kGameCenterInit, manager);
    lift_fcall(kGameCenterLogin);
    field<int>(self, 0x70) = 0x15;
}

// State 0x16: waits for the license check result; 1 continues to the network check.
void state_license_result(void *self) {
    unsigned char *state = slot_object(kDeviceStateSlot);
    if (state[9] != 0) {
        return;
    }
    if (*reinterpret_cast<int *>(state + 0xc) == 1) {
        field<int>(self, 0x70) = 0xe;
        field<int>(self, 0x68) = 0;
        return;
    }
    std::fprintf(stderr, "DownloadScene::update: license check failed (result %d); the authentication-failed dialog is not ported\n",
                 *reinterpret_cast<int *>(state + 0xc));
    std::abort();
}

// State 0xe: with a network connection the update check runs (0xf); offline goes straight to the data check (0x1a).
void state_network(void *self) {
    unsigned char *prot = reinterpret_cast<unsigned char *>(lift_fcall(kConnectProtGetInstance));
    const char *host = (prot[8] & 1) == 0 ? reinterpret_cast<const char *>(prot + 9)
                                           : *reinterpret_cast<const char **>(prot + 0x18);
    const bool connected = (lift_fcall(kDeviceIsNetworkConnect, host) & 1) != 0;
    field<int>(self, 0x70) = connected ? 0xf : 0x1a;
}

// State 0x1c: data present -> mount and go to the loading dialog; otherwise the download flow (not ported).
void state_obb_check(void *self) {
    if ((lift_fcall(kAndroidIsObbCheckExist) & 1) == 0) {
        std::fprintf(stderr, "DownloadScene::update: game data (OBB) missing; the download flow is not ported\n");
        std::abort();
    }
    lift_fcall(kAndroidSetObbMount);
    field<unsigned char>(self, 0x81) = 1;
    field<int>(self, 0x70) = 0x26;
}

// State 0x26: the "Now Loading..." dialog without a backdrop.
void state_loading_dialog(void *self) {
    delete_mess_win();
    void *win = new_mess_win(0x70000000);
    lift_fcall(kCommonDialogNoCreateDialogBack, win);
    lift_fcall(kCommonDialogCreateLittleLine1LoadButton, *mess_win_slot(), "Now Loading...");
    field<unsigned char>(self, 0x80) = 0;
    field<int>(self, 0x7c) = 0;
    field<int>(self, 0x70) = 0x27;
}

// State 0x27: waits for the mount while running the dialog.
void state_wait_mount(void *self) {
    void *win = *mess_win_slot();
    if (win == nullptr) {
        field<int>(self, 0x70) = 0x28;
        return;
    }
    lift_fcall(kCommonDialogUpdate, win);
    unsigned char *state = slot_object(kDeviceStateSlot);
    const int waited = *reinterpret_cast<int *>(state + 0x10);
    *reinterpret_cast<int *>(state + 0x10) = waited + 1;
    unsigned char opened = field<unsigned char>(self, 0x80);
    if (opened != 0) {
        field<int>(self, 0x7c) += 1;
    }
    if (state[0] == 0) {
        if (state[1] == 0) {
            if (waited < 0x77) {
                return;
            }
            if (waited > 0xe0e) {
                *reinterpret_cast<int *>(state + 0x10) = 0;
                state[1] = 0;
                lift_fcall(kAndroidSetObbMount);
                opened = field<unsigned char>(self, 0x80);
                field<unsigned char>(self, 0x81) = 1;
            }
        } else {
            state[1] = 0;
            lift_fcall(kAndroidSetObbMount);
            opened = field<unsigned char>(self, 0x80);
            field<unsigned char>(self, 0x81) = 1;
        }
        if (opened == 0) {
            field<unsigned char>(self, 0x80) = 1;
            lift_fcall(0x3bc320UL, *mess_win_slot(), 10);
        }
        return;
    }
    if (opened == 0) {
        field<int>(self, 0x70) = 0x28;
        delete_mess_win();
        return;
    }
    if (field<int>(self, 0x7c) > 0x3b) {
        field<int>(self, 0x70) = 0x28;
        lift_fcall(kCommonDialogClose, *mess_win_slot(), 10);
    }
}

// State 0x28: after the dialog is gone and ~0.5 s passed, saves the system data, adds bootpspScene and AppMain to
// the task manager, and removes this scene. Returns false when `self` has been deleted.
bool state_launch_game(void *self) {
    void *win = *mess_win_slot();
    if (win != nullptr) {
        lift_fcall(kCommonDialogUpdate, win);
        if ((lift_fcall(kCommonDialogIsFullClose, *mess_win_slot()) & 1) != 0) {
            delete_mess_win();
            field<int>(self, 0x78) = 0;
        }
        return true;
    }
    const int waited = field<int>(self, 0x78);
    field<int>(self, 0x78) = waited + 1;
    if (waited <= 0x1d) {
        return true;
    }
    void **save_slot = reinterpret_cast<void **>(slot_object(kSaveDataSlot));
    if (*save_slot == nullptr) {
        void *save = lift_new(kStSaveDataSize);
        lift_fcall(kStSaveDataCtor, save);
        *save_slot = save;
    }
    lift_fcall(kSystemDataSave);

    unsigned char *manager = field<unsigned char *>(self, 0x8);
    void *boot = lift_new(0x18);
    lift_fcall(kBootpspSceneCtor, boot);
    lift_fcall(kTaskManagerAddScene, manager, 0, boot);
    void *app = lift_new(0x28);
    lift_fcall(kAppMainCtor, app);
    lift_fcall(kTaskManagerAddScene, manager, 1, app);

    // this->vtable[4](this) (scene end hook), then erase this from the manager's scene vector, deleting it.
    unsigned long vtable = *reinterpret_cast<unsigned long *>(self);
    lift_icall(reinterpret_cast<void *>(vtable + 0x20), self);
    void **begin = *reinterpret_cast<void ***>(manager + 0x8);
    void **end = *reinterpret_cast<void ***>(manager + 0x10);
    bool deleted = false;
    for (void **it = begin; it < end;) {
        if (*it == self) {
            if (!deleted) {
                lift_icall(reinterpret_cast<void *>(vtable + 0x8), self);
                deleted = true;
            }
            std::memmove(it, it + 1, static_cast<size_t>(reinterpret_cast<unsigned char *>(end) -
                                                         reinterpret_cast<unsigned char *>(it + 1)));
            --end;
            *reinterpret_cast<void ***>(manager + 0x10) = end;
            continue;
        }
        ++it;
    }
    return !deleted;
}

// DownloadScene::update(float). The float argument is unused by this path, as in the binary.
void download_scene_update(void *self, float) {
    // VALKYRIE_TRACE_BOOT=1 prints each state change with the update count.
    static const bool trace = std::getenv("VALKYRIE_TRACE_BOOT") != nullptr;
    static unsigned updates = 0;
    static unsigned last_state = ~0u;
    ++updates;
    if (trace && field<unsigned>(self, 0x70) != last_state) {
        last_state = field<unsigned>(self, 0x70);
        std::fprintf(stderr, "boot: DownloadScene state 0x%x at update %u\n", last_state, updates);
    }
    lift_fcall(0x3aa100UL, 0xffffffffu);
    bool fades = true;
    switch (field<unsigned>(self, 0x70)) {
    case 0:
        state_title_start(self);
        break;
    case 1:
        state_fade_in(self, 0x5c, 0xb4, 3);
        break;
    case 2:
        state_fade_in(self, 0x60, 0xb5, 3);
        break;
    case 3:
        state_second_logo(self);
        break;
    case 4:
        state_fade_out(self);
        break;
    case 5:
        field<int>(self, 0x58) = 0;
        field<int>(self, 0x70) = 6;
        break;
    case 6:
        if ((lift_fcall(kAndroidIsPermissionCheck) & 1) != 0) {
            field<int>(self, 0x70) = 0xd;
            field<int>(self, 0x68) = 0;
        } else {
            std::fprintf(stderr, "DownloadScene::update: storage permission denied; the permission dialog flow is not ported\n");
            std::abort();
        }
        break;
    case 0xd:
        state_game_center(self);
        break;
    case 0x15:
        field<int>(self, 0x70) = 0x16;
        lift_fcall(kDeviceLvlCheck);
        break;
    case 0x16:
        state_license_result(self);
        break;
    case 0xe:
        state_network(self);
        break;
    case 0x1a:
        if (*mess_win_slot() != nullptr) {
            lift_fcall(kCommonDialogClose, *mess_win_slot(), 10);
        }
        field<int>(self, 0x70) = 0x1b;
        break;
    case 0x1b:
        if (*mess_win_slot() != nullptr) {
            lift_fcall(kCommonDialogUpdate, *mess_win_slot());
            if ((lift_fcall(kCommonDialogIsFullClose, *mess_win_slot()) & 1) == 0) {
                break;
            }
            delete_mess_win();
        }
        field<int>(self, 0x70) = 0x1c;
        break;
    case 0x1c:
        state_obb_check(self);
        break;
    case 0x26:
        state_loading_dialog(self);
        break;
    case 0x27:
        state_wait_mount(self);
        fades = false;
        break;
    case 0x28:
        if (!state_launch_game(self)) {
            return;  // self was deleted
        }
        fades = false;
        break;
    default:
        if (field<unsigned>(self, 0x70) < kStateCount) {
            std::fprintf(stderr, "DownloadScene::update: state %#x is not on the ported boot path\n", field<unsigned>(self, 0x70));
            std::abort();
        }
        break;
    }
    if (fades) {
        apply_fades(self);
    }
}

}  // namespace

static lift_fn_register lift_reg_download_scene_update(0x31f8acUL, reinterpret_cast<void *>(&download_scene_update));
