#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_std_error @ 0x3b88c0

void thunk_0x3b88c0__0x3b88c0(void);
void thunk_0x3b88c0__0x3b88c0(void)

{
  lift_icall((void *)&PTR_jpeg_std_error_00bafcf0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b88c0(0x2b88c0UL, (void *)static_cast<void (*)()>(&thunk_0x3b88c0__0x3b88c0));
