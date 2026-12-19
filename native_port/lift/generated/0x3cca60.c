#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsETC @ 0x3cca60

void __thiscall thunk_0x3cca60(Configuration *self)

{
  lift_icall((void *)&PTR_supportsETC_00bb9dc0, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cca60(0x2cca60UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3cca60));
