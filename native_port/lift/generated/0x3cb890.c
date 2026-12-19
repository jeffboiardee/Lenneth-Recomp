#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cross @ 0x3cb890

void thunk_0x3cb890(Vec3 *param_1,Vec3 *param_2,Vec3 *param_3)

{
  lift_icall((void *)&PTR_cross_00bb94d8, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb890(0x2cb890UL, (void *)static_cast<void (*)(Vec3 *, Vec3 *, Vec3 *)>(&thunk_0x3cb890));
