#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// subtract @ 0x3ce6d0

void thunk_0x3ce6d0(Vec3 *param_1,Vec3 *param_2,Vec3 *param_3)

{
  lift_icall((void *)&PTR_subtract_00bbabf8, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce6d0(0x2ce6d0UL, (void *)static_cast<void (*)(Vec3 *, Vec3 *, Vec3 *)>(&thunk_0x3ce6d0));
