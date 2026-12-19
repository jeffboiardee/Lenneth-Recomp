#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dot @ 0x3d83f0

void thunk_0x3d83f0(Vec3 *param_1,Vec3 *param_2)

{
  lift_icall((void *)&PTR_dot_00bbfa88, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d83f0(0x2d83f0UL, (void *)static_cast<void (*)(Vec3 *, Vec3 *)>(&thunk_0x3d83f0));
