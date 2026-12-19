#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsNPOT @ 0x3be320

void __thiscall thunk_0x3be320(Configuration *self)

{
  lift_icall((void *)&PTR_supportsNPOT_00bb2a20, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be320(0x2be320UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3be320));
