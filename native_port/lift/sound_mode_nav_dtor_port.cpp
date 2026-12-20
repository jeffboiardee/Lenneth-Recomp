// CMenuLibSound::~CMenuLibSound (D2, ELF 0x3296c4, generated/0x4296c4.c) compiled here under its own name and wrapped,
// so lift/sound_mode_nav_port.cpp forgets the screen when it goes.
#include "native_port/lift/fn_table.h"

namespace sound_mode_dtor_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace sound_mode_dtor_generated
#define lift_fn_register sound_mode_dtor_generated::no_register
#include "native_port/lift/generated/0x4296c4.c"
#undef lift_fn_register

void sound_mode_nav_gone(const void *menu);

namespace {
lift_x01 sound_mode_dtor(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                         uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                         double d7) {
    sound_mode_nav_gone(reinterpret_cast<void *>(a0));
    return asm_3296c4(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}
}  // namespace

static lift_fn_register lift_reg_sound_mode_dtor(0x3296c4UL, reinterpret_cast<void *>(&sound_mode_dtor));
