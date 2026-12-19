#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3c2dc0 @ 0x3c2dc0

void thunk_0x3c2dc0(void)

{
  lift_icall((void *)&PTR_FT_Done_Library_00bb4f70);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2dc0(0x2c2dc0UL, (void *)static_cast<void (*)()>(&thunk_0x3c2dc0));
