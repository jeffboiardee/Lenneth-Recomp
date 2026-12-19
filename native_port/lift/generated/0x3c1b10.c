#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createPerspective @ 0x3c1b10

void thunk_0x3c1b10(float param_1,float param_2,float param_3,float param_4,Mat4 *param_5)

{
  lift_icall((void *)&PTR_createPerspective_00bb4618, param_1, param_2, param_3, param_4, param_5);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1b10(0x2c1b10UL, (void *)static_cast<void (*)(float, float, float, float, Mat4 *)>(&thunk_0x3c1b10));
