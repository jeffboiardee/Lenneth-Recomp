#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of DownloadScene::init() (ELF 0x31f728). It zeroes a few fields of a static block and this+0x70, then makes
// sure the CSSBPManager singleton exists before calling Draw on it. Matches the disassembly.

#define PTR_singleton_00bc4ec0 LIFT_DATA_AT(0xac4ec0)
#define PTR_s_pInstance_00bc35b8 LIFT_DATA_AT(0xac35b8)

namespace {

constexpr unsigned long kCSSBPManagerBytes = 0x2e0;
constexpr unsigned long kCSSBPManagerCtor = 0x2e3b88UL;
constexpr unsigned long kCSSBPManagerDraw = 0x2e4190UL;

void download_scene_init(void *self) {
    auto *block = static_cast<unsigned char *>(*reinterpret_cast<void *const *>(&PTR_singleton_00bc4ec0));
    block[2] = 0;
    *reinterpret_cast<std::uint32_t *>(block + 4) = 0;
    *reinterpret_cast<std::uint16_t *>(block) = 0;
    *reinterpret_cast<std::uint32_t *>(block + 0x10) = 0;
    *reinterpret_cast<std::uint32_t *>(static_cast<unsigned char *>(self) + 0x70) = 0;

    void **holder = reinterpret_cast<void **>(*reinterpret_cast<void *const *>(&PTR_s_pInstance_00bc35b8));
    void *manager = *holder;
    if (manager == nullptr) {
        manager = ::operator new(kCSSBPManagerBytes);
        lift_fcall(kCSSBPManagerCtor, manager);
        *holder = manager;
    }
    lift_fcall(kCSSBPManagerDraw, manager);
}

lift_fn_register lift_reg_download_scene_init(0x31f728UL, reinterpret_cast<void *>(&download_scene_init));

}  // namespace
