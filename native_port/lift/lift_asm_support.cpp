#include <cstdint>

// Support for code translated by matching/loop/asm2c.py.
//
// lift_x8_pass carries x8, the AAPCS64 indirect result register, from an asm2c call site to an asm2c function: a
// function returning a non-trivially-copyable aggregate (a libc++ __bit_iterator, std::string, ...) writes its
// result through x8, which the C calls between translated functions cannot pass. The caller stores its x8 here
// immediately before each call and the callee loads it on entry, before making any call of its own.
extern "C" std::uint64_t lift_x8_pass = 0;
