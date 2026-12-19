#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithImage @ 0x3c03e0

void __thiscall thunk_0x3c03e0(void)

{
  lift_icall((void *)&PTR_initWithImage_00bb3a80);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c03e0(0x2c03e0UL, (void *)static_cast<void (*)()>(&thunk_0x3c03e0));
