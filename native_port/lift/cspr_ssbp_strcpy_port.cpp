// Two symbol-less helpers in the CSprSSBP / ss::Player text that Ghidra could only decompile as raw register
// traffic.
//
// FUN_003e51a8 (raw 0x2e51a8) is CSprSSBP's bounded strcpy: (dst, size, <x2 unused>, ...) calling
// __vsprintf_chk(dst, 0, size, "%s", va) on the first variadic argument, which every caller loads into x3.
// FUN_0040ea94 (raw 0x30ea94) is libc++'s __throw_bad_function_call, reached when ss::Player invokes an empty
// std::function.
#include "native_port/lift/ghidra_shim.h"

#include <cstdio>
#include <cstdlib>

extern "C" void FUN_003e51a8(char *dst, unsigned long size, long, const char *src) {
    if (size == 0) return;
    snprintf(dst, size, "%s", src ? src : "");
}

extern "C" void FUN_0040ea94(void) {
    fprintf(stderr, "ss::Player: empty std::function invoked (bad_function_call)\n");
    abort();
}
