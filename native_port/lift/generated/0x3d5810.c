#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Ref @ 0x3d5810

void __thiscall thunk_0x3d5810(Ref *self)

{
  lift_icall((void *)&PTR__Ref_00bbe498, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5810(0x2d5810UL, (void *)static_cast<void (*)(Ref *)>(&thunk_0x3d5810));
