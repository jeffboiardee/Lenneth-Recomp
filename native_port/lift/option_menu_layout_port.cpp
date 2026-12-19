// Options menu (from the title) layout override: CMenuOption::InitTitle (ELF 0x32c64c) runs as converted
// (generated/0x42c64c.c, included here under another name), then the buttons are moved or hidden per kLayout (see
// lift/menu_layout.h). CMenuOption keeps 11 StInfoSSAE* at +0xf0 + 8*i: 1-6 are the six option buttons, 10 is Back.
// The camp menu's Options (CMenuOption::InitCamp) is unchanged.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
#include "native_port/lift/menu_layout.h"

namespace option_menu_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace option_menu_generated
#define lift_fn_register option_menu_generated::no_register
#define CMenuOption_InitTitle CMenuOption_InitTitle_generated
#include "native_port/lift/generated/0x42c64c.c"
#undef CMenuOption_InitTitle
#undef lift_fn_register

namespace {

// Extras and Licenses removed; the other four close up into two rows in reading order.
constexpr menu_layout::Move kLayout[] = {
    {"Extras", 936.0f, 183.0f, -1.0f, 0.0f},
    {"Licenses", 340.0f, 463.0f, -1.0f, 0.0f},
    {"Tips", 340.0f, 323.0f, 936.0f, 183.0f},
    {"Achievements", 936.0f, 323.0f, 340.0f, 323.0f},
    {"Cloud Sync", 936.0f, 463.0f, 936.0f, 323.0f},
};

}  // namespace

void CMenuOption_InitTitle(CMenuOption *self) {
    CMenuOption_InitTitle_generated(self);
    menu_layout::apply("options", reinterpret_cast<unsigned char **>(reinterpret_cast<unsigned char *>(self) + 0xf0),
                       11, kLayout);
}

static lift_fn_register lift_reg_option_menu_init_title(0x32c64cUL, reinterpret_cast<void *>(&CMenuOption_InitTitle));
