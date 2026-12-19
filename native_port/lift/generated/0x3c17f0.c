#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Vec3 @ 0x3c17f0

void __thiscall thunk_0x3c17f0(Vec3 *self)

{
  lift_icall((void *)&PTR__Vec3_00bb4488, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c17f0(0x2c17f0UL, (void *)static_cast<void (*)(Vec3 *)>(&thunk_0x3c17f0));
