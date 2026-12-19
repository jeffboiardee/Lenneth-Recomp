// Host definitions for runtime symbols the lifted code references but Ghidra does not lift.
// This file does not include the generated shim headers, so its linkage matches the C-linkage declarations in engine_stubs.h.

#include <cstdint>
#include <cstdio>
#include <cstdlib>

extern "C" void* lift_new(unsigned long size) {
  return std::calloc(1, size ? size : 1);
}

extern "C" void lift_delete(void* p) {
  std::free(p);
}

// Stack-protector guard read through tpidr_el0 (see ghidra_shim.h).
extern "C" uint64_t lift_tls_canary[32] = {0x5a17c0de5a17c0deULL};
