#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Quaternion @ 0x3d6ee0

void __thiscall thunk_0x3d6ee0(Quaternion *self)

{
  lift_icall((void *)&PTR_Quaternion_00bbf000, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d6ee0(0x2d6ee0UL, (void *)static_cast<void (*)(Quaternion *)>(&thunk_0x3d6ee0));
