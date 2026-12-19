#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// transposeMatrix @ 0x3bf920

void thunk_0x3bf920(float *param_1,float *param_2)

{
  lift_icall((void *)&PTR_transposeMatrix_00bb3520, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bf920(0x2bf920UL, (void *)static_cast<void (*)(float *, float *)>(&thunk_0x3bf920));
