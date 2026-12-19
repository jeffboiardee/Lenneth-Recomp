#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Vec3 @ 0x3cd360

void __thiscall thunk_0x3cd360(Vec3 *self)

{
  lift_icall((void *)&PTR_Vec3_00bba240, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd360(0x2cd360UL, (void *)static_cast<void (*)(Vec3 *)>(&thunk_0x3cd360));
