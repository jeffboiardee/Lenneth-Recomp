// Title menu layout override: CMenuTitle::init (ELF 0x33f6f4) runs as converted (generated/0x43f6f4.c, included here
// under another name), then the buttons are moved or hidden per kLayout (see lift/menu_layout.h).
// CMenuTitle keeps its 8 buttons (CSprSSBP::StInfoSSAE*) at +0x118 + 8*i.
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
#include "native_port/lift/menu_layout.h"

// The converted init, compiled here without its own registration.
namespace title_menu_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace title_menu_generated
#define lift_fn_register title_menu_generated::no_register
#define CMenuTitle_init CMenuTitle_init_generated
#include "native_port/lift/generated/0x43f6f4.c"
#undef CMenuTitle_init
#undef lift_fn_register

namespace {

// Top row: New Game. Bottom row: Prologue, Collection, Options (Purchase removed), centred like the original row.
constexpr menu_layout::Move kLayout[] = {
    {"Prologue", 941.0f, 606.0f, 439.0f, 606.0f},
    {"Collection", 338.0f, 606.0f, 640.0f, 606.0f},
    {"Options", 539.0f, 606.0f, 841.0f, 606.0f},
    {"Purchase", 740.0f, 606.0f, -1.0f, 0.0f},
};

}  // namespace

void CMenuTitle_init(CMenuTitle *self, int mode) {
    CMenuTitle_init_generated(self, mode);
    menu_layout::apply("title", reinterpret_cast<unsigned char **>(reinterpret_cast<unsigned char *>(self) + 0x118), 8,
                       kLayout);
}

static lift_fn_register lift_reg_title_menu_init(0x33f6f4UL, reinterpret_cast<void *>(&CMenuTitle_init));
