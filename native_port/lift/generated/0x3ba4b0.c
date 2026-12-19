#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithData @ 0x3ba4b0

void thunk_0x3ba4b0(void)

{
  lift_icall((void *)&PTR_initWithData_00bb0ae8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba4b0(0x2ba4b0UL, (void *)static_cast<void (*)()>(&thunk_0x3ba4b0));
