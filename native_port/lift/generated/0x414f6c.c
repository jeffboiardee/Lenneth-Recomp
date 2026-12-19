#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// frand @ 0x414f6c

/* ss_frand(unsigned int) */

float ss_frand(uint param_1)

{
  return (float)(param_1 >> 9 | 0x3f800000) + -1.0;
}


static lift_fn_register lift_reg_ss_frand(0x314f6cUL, (void *)static_cast<float (*)(uint)>(&ss_frand));
