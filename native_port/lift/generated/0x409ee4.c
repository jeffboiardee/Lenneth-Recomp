#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// parcentVal @ 0x409ee4

/* ss_Player_parcentVal(float, float, float) */

float ss_Player_parcentVal(float param_1,float param_2,float param_3)

{
  return (param_1 - param_2) * param_3 + param_2;
}


static lift_fn_register lift_reg_ss_Player_parcentVal(0x309ee4UL, (void *)static_cast<float (*)(float, float, float)>(&ss_Player_parcentVal));
