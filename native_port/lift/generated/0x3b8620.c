#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createOrthographicOffCenter @ 0x3b8620

void thunk_0x3b8620(float param_1,float param_2,float param_3,float param_4,float param_5,float param_6,
               Mat4 *param_7)

{
  lift_icall((void *)&PTR_createOrthographicOffCenter_00bafba0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8620(0x2b8620UL, (void *)static_cast<void (*)(float, float, float, float, float, float, Mat4 *)>(&thunk_0x3b8620));
