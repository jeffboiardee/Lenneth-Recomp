#include "native_port/lift/ghidra_shim.h"

// Bodies lifted from 0x8696e4 and 0x85e2b8. They are C++ definitions, so their names are mangled.
void s3tc_decode(undefined8 *, long, int, int, int);
void atitc_decode(undefined8 *, long, int, int, int);

// Callers reach these through the macros that generator emits for s3tc_decode and atitc_decode.
// The arguments arrive as void pointers, so each is cast back to the body's types.
extern "C" void s3tc_decode_bridge(void *a, void *b, int c, int d, int e) {
    s3tc_decode(static_cast<undefined8 *>(a), reinterpret_cast<long>(b), c, d, e);
}

extern "C" void atitc_decode_bridge(void *a, void *b, int c, int d, int e) {
    atitc_decode(static_cast<undefined8 *>(a), reinterpret_cast<long>(b), c, d, e);
}
