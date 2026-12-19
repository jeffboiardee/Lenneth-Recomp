#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of BackKeyAnimManager::BackKeyAnimManager() (ELF 0x2e1128), built by Lib_SceneManager::update the first
// time the BACK key is released. The generated body lost the sret result of Size::operator- (its height feeds the y
// position), so it is excluded in CMakeLists.txt.
//
// Creates the "stsbar_info_backkey" SSAE from SSBP 11 on the game layer's node (+0x18) and keeps it at +0:
//   x = gameViewFullWidth / 2
//   y = 720 - gameViewOffsetRatioY * (gameViewFullHeight - 720) - 43      (Size constant 0x8c71f0 = 1280 x 720)
namespace {

constexpr unsigned long kCssbpManagerCtor = 0x2e3b88UL;
constexpr unsigned long kGetSsbp = 0x2e3ee0UL;
constexpr unsigned long kCreateSsae = 0x2e5280UL;
constexpr unsigned long kAddAnime = 0x2e5940UL;
constexpr unsigned long kSetPrio = 0x2e7644UL;
constexpr unsigned long kSetPos = 0x2e5d8cUL;

template <typename T>
T *got(unsigned long vaddr) {
    return *reinterpret_cast<T **>(&LIFT_DATA_AT(vaddr));
}

void back_key_anim_manager_ctor(void **self) {
    *self = nullptr;
    const float full_width = *got<float>(0xac2b40);    // gameViewFullWidth
    const float full_height = *got<float>(0xac5f48);   // gameViewFullHeight
    const float *base = reinterpret_cast<const float *>(&LIFT_DATA_AT(0x8c71f0));
    const float height_diff = full_height - base[1];   // (Size(full) - base).height

    void **manager_slot = got<void *>(0xac35b8);       // CSSBPManager::s_pInstance
    void *manager = *manager_slot;
    if (manager == nullptr) {
        manager = lift_new(0x2e0);
        lift_fcall(kCssbpManagerCtor, manager);
        *manager_slot = manager;
    }
    void *ssbp = reinterpret_cast<void *>(lift_fcall(kGetSsbp, manager, 11));
    unsigned char *game_layer = got<unsigned char>(0xac4868);  // s_game_layer
    void *parent = *reinterpret_cast<void **>(game_layer + 0x18);
    void *anim = reinterpret_cast<void *>(
        lift_fcall(kCreateSsae, ssbp, reinterpret_cast<const char *>(&LIFT_DATA_AT(0x8c7230)), 0, parent));
    *self = anim;
    if (anim == nullptr) {
        return;
    }
    lift_fcall(kAddAnime, anim, reinterpret_cast<const char *>(&LIFT_DATA_AT(0x91c1fb)), 0);  // "info"
    lift_fcall(kSetPrio, anim, 0x2789);
    const float ratio_y = *got<float>(0xac1c70);       // gameViewOffsetRatioY
    using SetPos = void (*)(void *, float, float);
    reinterpret_cast<SetPos>(lift_resolve(kSetPos))(anim, full_width * 0.5f, (720.0f - ratio_y * height_diff) + -43.0f);
}

}  // namespace

static lift_fn_register lift_reg_back_key_anim_manager_ctor(0x2e1128UL,
                                                            reinterpret_cast<void *>(&back_key_anim_manager_ctor));
