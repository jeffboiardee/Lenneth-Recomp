#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithMipmaps @ 0x3c25f0

void __thiscall thunk_0x3c25f0(void)

{
  lift_icall((void *)&PTR_initWithMipmaps_00bb4b88);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c25f0(0x2c25f0UL, (void *)static_cast<void (*)()>(&thunk_0x3c25f0));
