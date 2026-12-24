#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Lib_GameManager::setGameViewMode(int) (ELF 0x2df480). It reads the visible size stored at
// display+8 by setDisplaySize, derives the view scale and offsets for the mode, and then calls the virtuals at +0x80
// and +0xb8 on the first and third game layers. A mode of -1 keeps the current mode.

#define PTR_singleton_00bc03a0 LIFT_DATA_AT(0xac03a0)
#define PTR_s_game_layer_00bc4868 LIFT_DATA_AT(0xac4868)
#define PTR_s_gameViewScale_00bc59c0 LIFT_DATA_AT(0xac59c0)
#define PTR_s_gameViewFullWidth_00bc2b40 LIFT_DATA_AT(0xac2b40)
#define PTR_s_gameViewFullHeight_00bc5f48 LIFT_DATA_AT(0xac5f48)
#define PTR_s_gameViewOffsetX_00bc2450 LIFT_DATA_AT(0xac2450)
#define PTR_s_gameViewOffsetY_00bc4640 LIFT_DATA_AT(0xac4640)
#define PTR_s_gameViewOffsetYForRev_00bc0da8 LIFT_DATA_AT(0xac0da8)
#define PTR_s_gameViewMode_00bc08c0 LIFT_DATA_AT(0xac08c0)
#define PTR_s_modeIPhoneX_00bc0f90 LIFT_DATA_AT(0xac0f90)

namespace {

constexpr int kModeDefault = 0;
constexpr int kModeIPhoneX = 1;
constexpr int kModeKeepCurrent = -1;
constexpr unsigned long kVptrRefreshView = 0x80;
constexpr unsigned long kVptrSetOffset = 0xb8;
constexpr unsigned long kGameLayerThirdOffset = 0x10;
constexpr float kDesignWidthDefault = 1280.0f;
constexpr float kDesignHeightDefault = 720.0f;
constexpr float kDesignWidthIPhoneX = 1152.0f;
constexpr float kDesignHeightIPhoneX = 648.0f;
constexpr float kScaleIPhoneX = 0.9f;
// Host change: the picture is vertically centred. The original puts a quarter of the spare height below it and the rest
// above, where a phone shows the clock and battery strip that this host leaves out (generated/0x4caf14.c).
constexpr float kOffsetRatioY = 0.5f;

// Each PTR_* macro is a slot whose value is the address of the real storage.
void *slot_target(const void *ptrSlot) {
    return reinterpret_cast<void *>(lift_load(ptrSlot, 0, 8));
}

float &float_at(const void *ptrSlot) {
    return *static_cast<float *>(slot_target(ptrSlot));
}

int &int_at(const void *ptrSlot) {
    return *static_cast<int *>(slot_target(ptrSlot));
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + off);
}

void lib_game_manager_set_game_view_mode(int param) {
    // s_gameViewOffsetRatioY, the original's copy of the ratio (0.25) that the border panels and the Back button read.
    float_at(&LIFT_DATA_AT(0xac1c70)) = kOffsetRatioY;
    auto *display = static_cast<unsigned char *>(slot_target(&PTR_singleton_00bc03a0));
    float width = *reinterpret_cast<float *>(display + 8);
    float height = *reinterpret_cast<float *>(display + 0xc);

    float_at(&PTR_s_gameViewScale_00bc59c0) = 1.0f;
    float_at(&PTR_s_gameViewFullWidth_00bc2b40) = width;
    float_at(&PTR_s_gameViewFullHeight_00bc5f48) = height;

    int mode = int_at(&PTR_s_gameViewMode_00bc08c0);
    if (param != kModeKeepCurrent) {
        mode = param;
    }
    int_at(&PTR_s_gameViewMode_00bc08c0) = mode;

    float offsetX = 0.0f;
    float offsetY = 0.0f;
    float fVar11 = 1.0f;
    float fVar12 = 0.0f;

    bool iPhoneX = *static_cast<unsigned char *>(slot_target(&PTR_s_modeIPhoneX_00bc0f90)) != 0;
    int effective = iPhoneX ? mode : kModeDefault;

    if (effective == kModeIPhoneX) {
        fVar11 = kScaleIPhoneX;
        offsetX = (width - kDesignWidthIPhoneX) * 0.5f;
        fVar12 = height - kDesignHeightIPhoneX;
        float_at(&PTR_s_gameViewScale_00bc59c0) = kScaleIPhoneX;
        offsetY = fVar12;
    } else if (effective == kModeDefault) {
        float_at(&PTR_s_gameViewScale_00bc59c0) = 1.0f;
        fVar12 = (height - kDesignHeightDefault) * kOffsetRatioY;
        offsetX = (width - kDesignWidthDefault) * 0.5f;
        offsetY = fVar12;
    }
    float_at(&PTR_s_gameViewOffsetX_00bc2450) = offsetX;
    float_at(&PTR_s_gameViewOffsetY_00bc4640) = offsetY;
    float_at(&PTR_s_gameViewOffsetYForRev_00bc0da8) = height - (fVar12 + fVar11 * kDesignHeightDefault);

    auto *gameLayers = static_cast<unsigned char *>(slot_target(&PTR_s_game_layer_00bc4868));
    void *first = *reinterpret_cast<void **>(gameLayers);
    void *third = *reinterpret_cast<void **>(gameLayers + kGameLayerThirdOffset);
    float scale = float_at(&PTR_s_gameViewScale_00bc59c0);

    // Both calls are setScale(float): the first one takes the scale that the original leaves in s0.
    lift_icall(vtable_slot(first, kVptrRefreshView), first, scale);
    lift_icall(vtable_slot(first, kVptrSetOffset), first, offsetX, offsetY);

    lift_icall(vtable_slot(third, kVptrRefreshView), third, scale);
    lift_icall(vtable_slot(third, kVptrSetOffset), third, offsetX, offsetY);
}

}  // namespace

static lift_fn_register lift_reg_lib_game_manager_set_game_view_mode(0x2df480UL,
                                                                     reinterpret_cast<void *>(&lib_game_manager_set_game_view_mode));
