#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_abort @ 0x3c10f0

void thunk_0x3c10f0__0x3c10f0(void);
void thunk_0x3c10f0__0x3c10f0(void)

{
  lift_icall((void *)&PTR_jpeg_abort_00bb4108);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c10f0(0x2c10f0UL, (void *)static_cast<void (*)()>(&thunk_0x3c10f0__0x3c10f0));
