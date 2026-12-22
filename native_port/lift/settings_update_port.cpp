// CMenuOptionEnv::update (ELF 0x3381d8, generated/0x4381d8.c) compiled here under its own name and wrapped, to drop the
// click on the volume bars. While a bar (BGM / SE / Voice) is touched, update counts +0x2e0 once per touched bar and plays
// CMenuManager::SoundPlay(2) whenever the count reaches a multiple of 8. Clearing the count before each call keeps it at
// 3 or less, so changing a volume makes no sound; the other rows are unaffected. After it, the Tap to run switch
// (lift/settings_menu_port.cpp).
#include "native_port/lift/fn_table.h"

namespace settings_update_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace settings_update_generated
#define lift_fn_register settings_update_generated::no_register
#include "native_port/lift/generated/0x4381d8.c"
#undef lift_fn_register

void settings_menu_extra_update(void *menu);  // lift/settings_menu_port.cpp: the Tap to run switch

namespace {
lift_x01 settings_update(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                         uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                         double d7) {
    const std::int32_t zero = 0;
    std::memcpy(reinterpret_cast<unsigned char *>(a0) + 0x2e0, &zero, sizeof zero);
    const lift_x01 r = asm_3381d8(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
    settings_menu_extra_update(reinterpret_cast<void *>(a0));
    return r;
}
}  // namespace

static lift_fn_register lift_reg_settings_update(0x3381d8UL, reinterpret_cast<void *>(&settings_update));
