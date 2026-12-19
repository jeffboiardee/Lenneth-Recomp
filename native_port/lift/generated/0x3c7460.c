#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertI8ToFormat @ 0x3c7460

void thunk_0x3c7460(void)

{
  lift_icall((void *)&PTR_convertI8ToFormat_00bb72c0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7460(0x2c7460UL, (void *)static_cast<void (*)()>(&thunk_0x3c7460));
