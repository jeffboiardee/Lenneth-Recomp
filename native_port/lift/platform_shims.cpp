// Host definitions for runtime symbols the lifted code references but Ghidra does not lift.
// This file does not include the generated shim headers, so its linkage matches the C-linkage declarations in engine_stubs.h.

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#if defined(__APPLE__)
#include <malloc/malloc.h>
#elif defined(_WIN32)
#include <malloc.h>
#define malloc_size _msize
#else
#include <malloc.h>
#define malloc_size malloc_usable_size
#endif

extern "C" void* lift_new(unsigned long size) {
  return std::calloc(1, size ? size : 1);
}

// VALKYRIE_DEFER_WINDOW_FREE=1 (testing under libgmalloc): blocks the size of a field message window (0xb70) are
// freed 16 deletes later. Field::CFieldMessage::MessageOut (ELF 0x454940) deletes its own window and then reads a
// byte of it (+0xb37), as the original does; harmless with the system allocator, but guard malloc stops there.
extern "C" void lift_delete(void* p) {
  static const bool defer = std::getenv("VALKYRIE_DEFER_WINDOW_FREE") != nullptr;
  if (defer && p != nullptr && malloc_size(p) >= 0xb70 && malloc_size(p) < 0xc00) {
    static void* ring[16] = {};
    static unsigned next = 0;
    void* old = ring[next % 16];
    ring[next++ % 16] = p;
    std::free(old);
    return;
  }
  std::free(p);
}

// Stack-protector guard read through tpidr_el0 (see ghidra_shim.h).
extern "C" uint64_t lift_tls_canary[32] = {0x5a17c0de5a17c0deULL};
