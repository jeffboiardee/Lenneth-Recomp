#include <cstdint>

// Support for code translated by matching/loop/asm2c.py.
//
// lift_x8_pass carries x8, the AAPCS64 indirect result register, from an asm2c call site to an asm2c function: a
// function returning a non-trivially-copyable aggregate (a libc++ __bit_iterator, std::string, ...) writes its
// result through x8, which the C calls between translated functions cannot pass. The caller stores its x8 here
// immediately before each call and the callee loads it on entry, before making any call of its own.
extern "C" std::uint64_t lift_x8_pass = 0;
extern "C" std::uint64_t lift_sp_pass = 0;  // an asm2c caller's emulated sp, for its stack arguments

#include "native_port/lift/fn_table.h"

// cocos2d::log(char const*, ...) (0x7396c4) formats with an AAPCS64 va_list, which the host vsnprintf cannot read
// (and the output only went to logcat): a no-op here. It was bound to libm's log by name before.
namespace {
long cocos2d_log_noop() { return 0; }
}  // namespace
static lift_fn_register lift_reg_cocos2d_log(0x7396c4UL, reinterpret_cast<void *>(&cocos2d_log_noop));
// Debug aid: an instrumented asm2c file stores each label it passes here (matching/loop/instr_labels.sh), so a crash shows the last block.
extern "C" volatile unsigned long long lift_dbg_label = 0;
