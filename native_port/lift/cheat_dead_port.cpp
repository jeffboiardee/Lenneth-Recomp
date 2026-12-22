// Set_DeadPram (ELF 0x4e3d5c, generated/0x5e3d5c.c compiled here under another name): a fighter whose DME reached 0
// enters its dying state. With vp-settings.json cheats.infinite_hp a party member is refilled to full DME instead
// (valkyrie_cheat_spare_fighter, lift/vp_settings_game_port.cpp), so nobody in the party dies.
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace cheat_dead_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace cheat_dead_generated
#define lift_fn_register cheat_dead_generated::no_register
#include "native_port/lift/generated/0x5e3d5c.c"
#undef lift_fn_register

bool valkyrie_cheat_spare_fighter(unsigned char *fighter);

namespace {

lift_x01 set_dead_pram(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                       uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                       double d7) {
    if (valkyrie_cheat_spare_fighter(reinterpret_cast<unsigned char *>(a0))) return lift_x01{a0, a1};
    return asm_4e3d5c(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}

}  // namespace

static lift_fn_register lift_reg_set_dead_pram(0x4e3d5cUL, reinterpret_cast<void *>(&set_dead_pram));
