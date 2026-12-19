#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// crossVec3 @ 0x3bb720

void thunk_0x3bb720(float *param_1,float *param_2,float *param_3)

{
  lift_icall((void *)&PTR_crossVec3_00bb1420, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb720(0x2bb720UL, (void *)static_cast<void (*)(float *, float *, float *)>(&thunk_0x3bb720));
