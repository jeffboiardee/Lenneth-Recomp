// Checks the hand-ported libc++ throw helpers through their registered vaddrs: each must throw the matching
// host std exception carrying the message the generated caller passed.

#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>

#include "native_port/lift/fn_table.h"

namespace {

using ThrowFn = long (*)(...);

ThrowFn lookup(unsigned long vaddr) {
    return reinterpret_cast<ThrowFn>(lift_fn_table().at(vaddr));
}

int failures = 0;

void check(bool ok, const char *what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

}  // namespace

int main() {
    const char *msg = "map::at:  key not found";
    try {
        lookup(0x2ea158UL)(msg);
        check(false, "out_of_range helper did not throw");
    } catch (const std::out_of_range &e) {
        check(std::string(e.what()) == msg, "out_of_range message");
    } catch (...) {
        check(false, "out_of_range helper threw the wrong type");
    }

    const char *len_msg = "allocator<T>::allocate(size_t n) 'n' exceeds maximum supported size";
    try {
        lookup(0x2df284UL)(len_msg);
        check(false, "length_error helper did not throw");
    } catch (const std::length_error &e) {
        check(std::string(e.what()) == len_msg, "length_error message");
    } catch (...) {
        check(false, "length_error helper threw the wrong type");
    }

    if (failures != 0) {
        return EXIT_FAILURE;
    }
    std::printf("std_throw_test: all checks passed\n");
    return EXIT_SUCCESS;
}
