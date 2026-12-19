#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLookAt @ 0x3b9a50

void thunk_0x3b9a50(float param_1,float param_2,float param_3,float param_4,float param_5,float param_6,
               float param_7,float param_8,float param_9,Mat4 *param_10)

{
  lift_icall((void *)&PTR_createLookAt_00bb05b8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9a50(0x2b9a50UL, (void *)static_cast<void (*)(float, float, float, float, float, float, float, float, float, Mat4 *)>(&thunk_0x3b9a50));
