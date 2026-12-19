#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Vec3 @ 0x3d8160

void __thiscall thunk_0x3d8160(Vec3 *self,float param_1,float param_2,float param_3)

{
  lift_icall((void *)&PTR_Vec3_00bbf940, self, param_1, param_2, param_3);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d8160(0x2d8160UL, (void *)static_cast<void (*)(Vec3 *, float, float, float)>(&thunk_0x3d8160));
