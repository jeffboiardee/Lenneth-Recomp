// CSprSSBP::StInfoSSAE::Clean (ELF 0x2e46c0, generated/0x3e46c0.c) compiled here under other names and wrapped. Every
// button passes through Clean before its slot is reset (CSprSSBP::DestroySSAE) or its CSprSSBP frees the whole slot
// array (CSprSSBP::~CSprSSBP), so lift/pad_nav_port.cpp forgets the button first: keyboard / controller navigation
// keeps button pointers across updates, and touching one after its screen was freed crashed after saving.
#include "native_port/lift/fn_table.h"

namespace ssae_clean_generated {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace ssae_clean_generated
#define lift_fn_register ssae_clean_generated::no_register
#define CSprSSBP_StInfoSSAE_Clean CSprSSBP_StInfoSSAE_Clean_generated
#include "native_port/lift/generated/0x3e46c0.c"
#undef CSprSSBP_StInfoSSAE_Clean
#undef lift_fn_register

void pad_nav_forget(const void *ssae);

namespace {
lift_x01 ssae_clean(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6,
                    uint64_t a7, double d0, double d1, double d2, double d3, double d4, double d5, double d6,
                    double d7) {
    pad_nav_forget(reinterpret_cast<const void *>(a0));
    return asm_2e46c0(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}
}  // namespace

void CSprSSBP_StInfoSSAE_Clean(StInfoSSAE *self) {
    ssae_clean(reinterpret_cast<uint64_t>(self), 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
}

static lift_fn_register lift_reg_ssae_clean(0x2e46c0UL, reinterpret_cast<void *>(&ssae_clean));
