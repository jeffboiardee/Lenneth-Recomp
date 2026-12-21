#include <cstdint>

// Support for code translated by matching/loop/asm2c.py.
//
// lift_x8_pass carries x8, the AAPCS64 indirect result register, from an asm2c call site to an asm2c function: a
// function returning a non-trivially-copyable aggregate (a libc++ __bit_iterator, std::string, ...) writes its
// result through x8, which the C calls between translated functions cannot pass. The caller stores its x8 here
// immediately before each call and the callee loads it on entry, before making any call of its own.
extern "C" std::uint64_t lift_x8_pass = 0;
extern "C" std::uint64_t lift_sp_pass = 0;  // an asm2c caller's emulated sp, for its stack arguments

// lift_x8_tramp: asm2c call sites reach their callee through lift_call_args<lift_x01>, whose C call leaves the host's
// x8 undefined. A hand port that returns an aggregate by value (std::string, cocos2d::Data, ...) writes its result
// through the host x8, so lift_call_args sends those calls here: it loads x8 from lift_x8_pass and branches to
// lift_tramp_target with every argument register (x0-x7, d0-d7) and sp untouched. asm2c callees ignore the host x8.
extern "C" void *lift_tramp_target = nullptr;
#if defined(__aarch64__) && defined(__APPLE__)
__asm__(".text\n"
        ".globl _lift_x8_tramp\n"
        ".p2align 2\n"
        "_lift_x8_tramp:\n"
        "  adrp x16, _lift_x8_pass@PAGE\n"
        "  ldr x8, [x16, _lift_x8_pass@PAGEOFF]\n"
        "  adrp x16, _lift_tramp_target@PAGE\n"
        "  ldr x16, [x16, _lift_tramp_target@PAGEOFF]\n"
        "  br x16\n");
#elif defined(__aarch64__)
__asm__(".text\n"
        ".globl lift_x8_tramp\n"
        ".p2align 2\n"
        "lift_x8_tramp:\n"
        "  adrp x16, lift_x8_pass\n"
        "  ldr x8, [x16, :lo12:lift_x8_pass]\n"
        "  adrp x16, lift_tramp_target\n"
        "  ldr x16, [x16, :lo12:lift_tramp_target]\n"
        "  br x16\n");
#endif

#include "native_port/lift/fn_table.h"

// cocos2d::log(char const*, ...) (0x7396c4) formats with an AAPCS64 va_list, which the host vsnprintf cannot read
// (and the output only went to logcat): a no-op here. It was bound to libm's log by name before.
namespace {
long cocos2d_log_noop() { return 0; }
}  // namespace
static lift_fn_register lift_reg_cocos2d_log(0x7396c4UL, reinterpret_cast<void *>(&cocos2d_log_noop));
// Debug aid: an instrumented asm2c file stores each label it passes here (matching/loop/instr_labels.sh), so a crash shows the last block.
extern "C" volatile unsigned long long lift_dbg_label = 0;
