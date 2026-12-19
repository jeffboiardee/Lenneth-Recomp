#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x3c6e80

void thunk_0x3c6e80(void)

{
  lift_icall((void *)&PTR_getInstance_00bb6fd0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6e80(0x2c6e80UL, (void *)static_cast<void (*)()>(&thunk_0x3c6e80));
