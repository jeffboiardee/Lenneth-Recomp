#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBitmapFromJavaShadowStroke @ 0x3b8d80

void __thiscall thunk_0x3b8d80(void)

{
  lift_icall((void *)&PTR_getBitmapFromJavaShadowStroke_00baff50);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8d80(0x2b8d80UL, (void *)static_cast<void (*)()>(&thunk_0x3b8d80));
