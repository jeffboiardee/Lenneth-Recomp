#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of WindowManager::ButtonDataMgr::clear() (ELF 0x3ad3bc). Returns at once when this->scroll (+0) is null,
// which is always the case while the WINDOW_DATA ctor is a no-op. The non-null path calls real bodies that are not
// ported yet (CSprSSBP::DestroySSAE, BUTTON_DATA::clear, ScrollModule), so it is dormant until those are registered.

#define PTR_s_pInstance_00bc35b8 LIFT_DATA_AT(0xac35b8)

namespace {

constexpr unsigned long kCSSBPManagerBytes = 0x2e0;
constexpr unsigned long kCSSBPManagerCtor = 0x2e3b88UL;
constexpr unsigned long kCSSBPGetSSBP = 0x2e3ee0UL;
constexpr unsigned long kCSprSSBPDestroySSAE = 0x2e524cUL;
constexpr unsigned long kButtonDataClear = 0x3ad1b4UL;
constexpr unsigned long kScrollResetButtonList = 0x3b4718UL;
constexpr unsigned long kScrollResetScrollVal = 0x3b472cUL;
constexpr unsigned long kScrollSetScrollBarAlpha = 0x3b5030UL;
constexpr unsigned long kButtonElementStride = 0x48;
constexpr unsigned long kClearPatternVaddr = 0x8e52d0UL;

void **cssbp_manager_holder() {
    return reinterpret_cast<void **>(*reinterpret_cast<void *const *>(&PTR_s_pInstance_00bc35b8));
}

void *ensure_cssbp_manager() {
    void **holder = cssbp_manager_holder();
    if (*holder == nullptr) {
        void *manager = ::operator new(kCSSBPManagerBytes);
        lift_fcall(kCSSBPManagerCtor, manager);
        *holder = manager;
    }
    return *holder;
}

void button_data_mgr_clear(void *self) {
    auto *words = static_cast<unsigned long *>(self);
    if (words[0] == 0) {
        return;
    }

    unsigned long begin = words[1];
    unsigned long end = words[2];
    std::uint32_t count = static_cast<std::uint32_t>((end - begin) / kButtonElementStride);

    for (std::uint32_t i = 0; i < count; ++i) {
        void *manager = ensure_cssbp_manager();
        long sprite = lift_fcall(kCSSBPGetSSBP, manager, 4L);
        unsigned long element = words[1] + i * kButtonElementStride;
        lift_fcall(kCSprSSBPDestroySSAE, sprite, *reinterpret_cast<unsigned long *>(element));
        lift_fcall(kButtonDataClear, element);
    }

    if (count != 0) {
        lift_fcall(kScrollResetButtonList, words[0]);
        lift_fcall(kScrollResetScrollVal, words[0]);
    }
    if (words[0] != 0) {
        lift_fcall(kScrollSetScrollBarAlpha, words[0], 0.0f);
    }

    words[0] = 0;
    static_cast<unsigned char *>(self)[0x30] = 0;
    words[2] = words[1];
    std::memcpy(static_cast<unsigned char *>(self) + 0x20, &LIFT_DATA_AT(kClearPatternVaddr), 16);
}

lift_fn_register lift_reg_button_data_mgr_clear(0x3ad3bcUL, reinterpret_cast<void *>(&button_data_mgr_clear));

}  // namespace
