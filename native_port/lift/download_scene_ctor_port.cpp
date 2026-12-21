#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/virtual_pad_construct.h"

// Hand port of DownloadScene::DownloadScene() (ELF 0x31f200). Matches the disassembly.
// Divergences:
//   - VirtualPad::setDispCtrl (ELF 0x3d5a14) is a TEMPORARY no-op. It is not ported yet (1924 bytes).
//   - The inlined static-local guards and their __cxa_atexit registrations are replaced by process-lifetime state.
//   - The LiteDrawScreenFill game-layer argument is gameLayers[1], as the disassembly loads it (lib_scene_manager_port
//     uses gameLayers[0] for a different call).

#define PTR_vtable_00bc1b48 LIFT_DATA_AT(0xac1b48)
#define PTR_s_game_layer_00bc4868 LIFT_DATA_AT(0xac4868)
#define PTR_s_pInstance_00bc5e48 LIFT_DATA_AT(0xac5e48)
#define PTR_s_pInstance_00bc0c98 LIFT_DATA_AT(0xac0c98)
#define PTR_shop_00bc00f8 LIFT_DATA_AT(0xac00f8)
#define PTR_singleton_00bc21c0 LIFT_DATA_AT(0xac21c0)

namespace {

constexpr unsigned long kVirtualPadSetPadMode = 0x3d1854UL;
constexpr unsigned long kVirtualPadSetEnablePadCtrl = 0x3d7fb8UL;
constexpr unsigned long kVirtualPadSetDispCtrl = 0x3d5a14UL;
constexpr unsigned long kLiteDrawScreenFillInit = 0x3aa09cUL;
constexpr unsigned long kStSaveDataCtor = 0x2e2f4cUL;
constexpr unsigned long kStSaveDataBytes = 0x594;
constexpr unsigned long kCVPSystemDataLoad = 0x324e28UL;
constexpr unsigned long kCVPDataBaseCtor = 0x3215d8UL;
constexpr unsigned long kCVPDataBaseBytes = 0xa68;
constexpr unsigned long kCVPDataBaseUpdateStorageSaveData = 0x323cacUL;
constexpr unsigned long kCVPDataBaseSetIsCheckTitleSave = 0x323404UL;
constexpr unsigned long kSoundManagerGetInstance = 0x2e09e4UL;
constexpr unsigned long kSoundManagerInit = 0x2fedc8UL;
constexpr unsigned long kSoundManagerClearReservationSoundData = 0x300e50UL;
constexpr unsigned long kSaveBitTable = 0x8caac4UL;
constexpr unsigned long kShopTblEntrySize = 0x98;
constexpr unsigned long kShopTblEntryFlagOffset = 0x50;
constexpr std::size_t kSaveBitTableCount = 10;

// TEMPORARY no-op for VirtualPad::setDispCtrl(bool). See the header comment above.
void virtual_pad_set_disp_ctrl_stub(void *, bool) {}

void *lazy_singleton(void **holder, unsigned long size, unsigned long ctor) {
    if (*holder == nullptr) {
        void *obj = ::operator new(size);
        lift_fcall(ctor, obj);
        *holder = obj;
    }
    return *holder;
}

std::uint32_t read_u32(const unsigned char *p) {
    std::uint32_t v;
    std::memcpy(&v, p, sizeof v);
    return v;
}

std::int32_t read_s32(const unsigned char *p) {
    std::int32_t v;
    std::memcpy(&v, p, sizeof v);
    return v;
}

void download_scene_ctor(unsigned char *self) {
    *reinterpret_cast<std::uint32_t *>(self + 0x10) = 0;
    *reinterpret_cast<std::uint64_t *>(self) = lift_load(&PTR_vtable_00bc1b48, 0, 8) + 0x10;
    std::memset(self + 0x18, 0, 0x18);

    unsigned char *vpad = reinterpret_cast<unsigned char *>(lift_load(&PTR_singleton_00bc21c0, 0, 8));
    construct_virtual_pad_once(vpad);
    lift_fcall(kVirtualPadSetPadMode, vpad, 0);
    lift_fcall(kVirtualPadSetEnablePadCtrl, vpad, 0, 0);
    virtual_pad_set_disp_ctrl_stub(vpad, false);

    std::memset(self + 0x30, 0, 0x52);

    void **gameLayers = reinterpret_cast<void **>(lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
    lift_fcall(kLiteDrawScreenFillInit, 0x20000001, gameLayers[1]);

    void *save = lazy_singleton(reinterpret_cast<void **>(lift_load(&PTR_s_pInstance_00bc5e48, 0, 8)),
                                kStSaveDataBytes, kStSaveDataCtor);
    lift_fcall(kCVPSystemDataLoad, save);

    void *db = lazy_singleton(reinterpret_cast<void **>(lift_load(&PTR_s_pInstance_00bc0c98, 0, 8)),
                              kCVPDataBaseBytes, kCVPDataBaseCtor);
    lift_fcall(kCVPDataBaseUpdateStorageSaveData, db);

    // For each table entry whose save bit is set, flag its ShopTbl entry (+0x50) with 1.
    const unsigned char *table = lift_data_base + (kSaveBitTable - LIFT_DATA_IMAGE_LO);
    auto *shopTbl = reinterpret_cast<unsigned char *>(lift_load(&PTR_shop_00bc00f8, 0, 8));
    std::uint32_t saveBits = read_u32(static_cast<const unsigned char *>(save) + 0x1c);
    for (std::size_t k = 0; k < kSaveBitTableCount; ++k) {
        const unsigned char *entry = table + k * 8;
        std::uint32_t bit = 1u << (read_u32(entry) & 31u);
        if ((bit & saveBits) != 0) {
            std::int32_t index = read_s32(entry + 4);
            *reinterpret_cast<std::int32_t *>(shopTbl + index * kShopTblEntrySize + kShopTblEntryFlagOffset) = 1;
        }
    }

    void *sound = reinterpret_cast<void *>(lift_fcall(kSoundManagerGetInstance));
    lift_fcall(kSoundManagerInit, sound);
    sound = reinterpret_cast<void *>(lift_fcall(kSoundManagerGetInstance));
    lift_fcall(kSoundManagerClearReservationSoundData, sound);

    lift_fcall(kCVPDataBaseSetIsCheckTitleSave, db, 0);
}

lift_fn_register lift_reg_download_scene_ctor(0x31f200UL, reinterpret_cast<void *>(&download_scene_ctor));
// VirtualPad::setDispCtrl (0x3d5a14) is registered by virtual_pad_set_disp_ctrl_port.cpp.

}  // namespace
