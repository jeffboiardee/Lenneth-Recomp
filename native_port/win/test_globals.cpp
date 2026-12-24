// Globals that the game defines in src/game_main.cpp and lift/lift_asm_support.cpp, for the host tests that link
// translated sources without those files. Weak, so a test that defines its own (tests/lift_abi_test.cpp) keeps it.
#include <cstdint>

extern "C" {
__attribute__((weak)) char lift_fatal_note[256] = {};
__attribute__((weak)) std::uint64_t lift_x8_pass = 0;
__attribute__((weak)) std::uint64_t lift_sp_pass = 0;
}
