#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// multiplyMatrix @ 0x3c91e0

void thunk_0x3c91e0(float *param_1,float *param_2,float *param_3)

{
  lift_icall((void *)&PTR_multiplyMatrix_00bb8180, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c91e0(0x2c91e0UL, (void *)static_cast<void (*)(float *, float *, float *)>(&thunk_0x3c91e0));
