#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLookAt @ 0x3d1910

void thunk_0x3d1910(Vec3 *param_1,Vec3 *param_2,Vec3 *param_3,Mat4 *param_4)

{
  lift_icall((void *)&PTR_createLookAt_00bbc518, param_1, param_2, param_3, param_4);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1910(0x2d1910UL, (void *)static_cast<void (*)(Vec3 *, Vec3 *, Vec3 *, Mat4 *)>(&thunk_0x3d1910));
