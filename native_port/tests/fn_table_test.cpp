#include "native_port/lift/fn_table.h"

#include <cstdio>

static int add_two(int x) { return x + 2; }

static lift_fn_register reg_add_two(0x1234UL, reinterpret_cast<void *>(&add_two));

int main() {
    auto fn = reinterpret_cast<int (*)(int)>(lift_resolve(0x1234UL));
    if (fn(40) != 42) {
        std::fprintf(stderr, "fn_table_test: resolved function returned wrong value\n");
        return 1;
    }
    std::printf("fn_table_test: ok\n");
    return 0;
}
