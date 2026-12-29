// CMenuLibMovie::Action (ELF 0x3302e4, generated/0x4302e4.c) compiled here under its own name, for
// lift/movie_gallery_nav_port.cpp to wrap (each generated file needs a translation unit of its own).
#include "native_port/lift/fn_table.h"

namespace movie_gallery_action_generated_ns {
struct no_register {
    no_register(unsigned long, void *) {}
};
}  // namespace movie_gallery_action_generated_ns
#define lift_fn_register movie_gallery_action_generated_ns::no_register
#include "native_port/lift/generated/0x4302e4.c"
#undef lift_fn_register

lift_x01 movie_gallery_action_generated(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5,
                                        uint64_t a6, uint64_t a7, double d0, double d1, double d2, double d3, double d4,
                                        double d5, double d6, double d7) {
    return asm_3302e4(a0, a1, a2, a3, a4, a5, a6, a7, d0, d1, d2, d3, d4, d5, d6, d7);
}
