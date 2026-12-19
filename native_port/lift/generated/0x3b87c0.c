#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_free_large @ 0x3b87c0

void thunk_0x3b87c0__0x3b87c0(void);
void thunk_0x3b87c0__0x3b87c0(void)

{
  lift_icall((void *)&PTR_jpeg_free_large_00bafc70);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b87c0(0x2b87c0UL, (void *)static_cast<void (*)()>(&thunk_0x3b87c0__0x3b87c0));
