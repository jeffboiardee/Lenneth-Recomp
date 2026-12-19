#include <cmath>
#include <cstdlib>

#include "native_port/lift/fn_table.h"

// The PLT entries of sinf (vaddr 0x2bcb20), cosf (0x2b81b0) and rand (0x2cca50) bound to the host libm/libc. Their
// generated thunk bodies are excluded in CMakeLists.txt: defined under the libc names, they shadowed the host
// functions for every caller in the binary.
namespace {
float host_sinf(float x) { return std::sin(x); }
float host_cosf(float x) { return std::cos(x); }
int host_rand() { return std::rand(); }
}  // namespace

static lift_fn_register lift_reg_plt_sinf(0x2bcb20UL, reinterpret_cast<void *>(&host_sinf));
static lift_fn_register lift_reg_plt_cosf(0x2b81b0UL, reinterpret_cast<void *>(&host_cosf));
static lift_fn_register lift_reg_plt_rand(0x2cca50UL, reinterpret_cast<void *>(&host_rand));
