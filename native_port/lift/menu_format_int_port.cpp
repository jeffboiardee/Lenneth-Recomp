#include <cstdint>
#include <cstdio>

#include "native_port/lift/fn_table.h"

// Local copies of one variadic helper in the menu code: each formats its 4th argument (the first variadic one) with
// "%d" (0x91c658) into the 16-byte buffer x0, as __vsprintf_chk(x0, 0, 16, "%d", va). asm2c does not translate
// variadic __vsprintf_chk calls, so they are hand-ported here.
//   0x32a0f4: after CMenuLibSound::Draw (Sound Mode play time).
//   0x32f3cc: after CMenuLibVoicePlay::Draw (Voice Collection playback screen).
namespace {
void menu_format_int(char *dst, std::uint64_t, std::uint64_t, std::uint64_t value) {
    std::snprintf(dst, 16, "%d", static_cast<int>(value));
}
}  // namespace

static lift_fn_register lift_reg_menu_format_int_sound(0x32a0f4UL, reinterpret_cast<void *>(&menu_format_int));
static lift_fn_register lift_reg_menu_format_int_voice(0x32f3ccUL, reinterpret_cast<void *>(&menu_format_int));
