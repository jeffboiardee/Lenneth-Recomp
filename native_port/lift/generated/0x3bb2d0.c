#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// autorelease @ 0x3bb2d0

void __thiscall thunk_0x3bb2d0(Ref *self)

{
  lift_icall((void *)&PTR_autorelease_00bb11f8, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bb2d0(0x2bb2d0UL, (void *)static_cast<void (*)(Ref *)>(&thunk_0x3bb2d0));
