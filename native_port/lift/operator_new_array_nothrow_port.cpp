#include <new>

#include "native_port/lift/fn_table.h"

// libc++ operator new[](size, nothrow_t const&) import (_ZnamRKSt9nothrow_t). The generated
// operator_new__ (Ghidra 0x3d2a10) calls it through the GOT slot at 0xabcd98, which the data image
// stores as 0x2b4630. No other registration covers that PLT target, so the host forwards to libc++.
namespace {

void *host_operator_new_array_nothrow(unsigned long size, std::nothrow_t *) {
    return ::operator new[](size, std::nothrow);
}

static lift_fn_register lift_reg_operator_new_array_nothrow(0x2b4630UL,
                                                            reinterpret_cast<void *>(&host_operator_new_array_nothrow));

}  // namespace
