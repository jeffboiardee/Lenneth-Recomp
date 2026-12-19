// Hand port of libc++'s __throw_out_of_range and __throw_length_error. The generated bodies build the
// exception through import typeinfo slots that the data image leaves unresolved, so each is defined here
// to throw the host std exception under its original symbol name. Both are also registered on their vaddrs
// so indirect calls resolve through lift_resolve.

#include <cstdarg>
#include <stdexcept>

#include "native_port/lift/fn_table.h"

// The generated callers declare these as C++ variadic functions, so the definitions use the same C++ signature to
// get matching mangled names. The message is the only argument; the variadic convention matches the callers' calls.
long FUN_003ea158(...) {
    va_list ap;
    va_start(ap, 0);
    const char *msg = va_arg(ap, const char *);
    va_end(ap);
    throw std::out_of_range(msg);
}

long FUN_003df284(...) {
    va_list ap;
    va_start(ap, 0);
    const char *msg = va_arg(ap, const char *);
    va_end(ap);
    throw std::length_error(msg);
}

// The original allocates a vtable'd exception object from the image and throws it. Its class is not identified
// in the binary, so this throws std::runtime_error; a catch that matches the original type would not match here.
// No generated caller references it directly, so it is reached only through a registered function pointer.
void FUN_0040ea94() {
    throw std::runtime_error("FUN_0040ea94");
}

static lift_fn_register lift_reg_out_of_range(0x2ea158UL, reinterpret_cast<void *>(&FUN_003ea158));
static lift_fn_register lift_reg_length_error(0x2df284UL, reinterpret_cast<void *>(&FUN_003df284));
static lift_fn_register lift_reg_throw_0040ea94(0x30ea94UL, reinterpret_cast<void *>(&FUN_0040ea94));
