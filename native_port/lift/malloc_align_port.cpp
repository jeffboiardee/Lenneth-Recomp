#include <cstdlib>

#include "native_port/lift/fn_table.h"

// Hand port of malloc_align(unsigned long size, unsigned long alignment) (vaddr 0x3f9348). The
// original tail-calls memalign(alignment, size) and (per its only caller, xpLibgpu::Init) returns
// the allocated pointer -- Ghidra rendered the function as void, dropping the return value.
// memalign isn't declared by macOS's libc (BSD/glibc legacy API); posix_memalign is the portable
// equivalent.
extern "C" void *malloc_align(unsigned long size, unsigned long alignment) {
    if (alignment < sizeof(void *)) {
        alignment = sizeof(void *);
    }
    void *ptr = nullptr;
    if (posix_memalign(&ptr, alignment, size) != 0) {
        return nullptr;
    }
    return ptr;
}

static lift_fn_register lift_reg_malloc_align(0x3f9348UL, reinterpret_cast<void *>(&malloc_align));
