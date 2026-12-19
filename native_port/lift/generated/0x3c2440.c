#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// transformVec4 @ 0x3c2440

void thunk_0x3c2440(float *param_1,float param_2,float param_3,float param_4,float param_5,
               float *param_6)

{
  lift_icall((void *)&PTR_transformVec4_00bb4ab0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2440(0x2c2440UL, (void *)static_cast<void (*)(float *, float, float, float, float, float *)>(&thunk_0x3c2440));
