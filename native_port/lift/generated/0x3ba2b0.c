#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_read_header @ 0x3ba2b0

void thunk_0x3ba2b0__0x3ba2b0(void);
void thunk_0x3ba2b0__0x3ba2b0(void)

{
  lift_icall((void *)&PTR_jpeg_read_header_00bb09e8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba2b0(0x2ba2b0UL, (void *)static_cast<void (*)()>(&thunk_0x3ba2b0__0x3ba2b0));
