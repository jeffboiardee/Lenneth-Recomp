#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// release @ 0x3c5d10

void __thiscall thunk_0x3c5d10(Ref *self)

{
  lift_icall((void *)&PTR_release_00bb6718, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5d10(0x2c5d10UL, (void *)static_cast<void (*)(Ref *)>(&thunk_0x3c5d10));
