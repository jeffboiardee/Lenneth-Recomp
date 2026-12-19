#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// normalize @ 0x3d4e70

void __thiscall thunk_0x3d4e70(Vec3 *self)

{
  lift_icall((void *)&PTR_normalize_00bbdfc8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4e70(0x2d4e70UL, (void *)static_cast<void (*)(Vec3 *)>(&thunk_0x3d4e70));
