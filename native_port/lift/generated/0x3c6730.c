#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x3c6730

void thunk_0x3c6730(void)

{
  lift_icall((void *)&PTR_destroyInstance_00bb6c28);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c6730(0x2c6730UL, (void *)static_cast<void (*)()>(&thunk_0x3c6730));
