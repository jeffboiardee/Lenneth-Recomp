#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsPVRTC @ 0x3b8590

void __thiscall thunk_0x3b8590(Configuration *self)

{
  lift_icall((void *)&PTR_supportsPVRTC_00bafb58, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8590(0x2b8590UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3b8590));
