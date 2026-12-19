#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x3c0320

void thunk_0x3c0320(void)

{
  lift_icall((void *)&PTR_getInstance_00bb3a20);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0320(0x2c0320UL, (void *)static_cast<void (*)()>(&thunk_0x3c0320));
