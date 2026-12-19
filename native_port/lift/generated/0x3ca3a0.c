#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_start_decompress @ 0x3ca3a0

void thunk_0x3ca3a0__0x3ca3a0(void);
void thunk_0x3ca3a0__0x3ca3a0(void)

{
  lift_icall((void *)&PTR_jpeg_start_decompress_00bb8a60);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca3a0(0x2ca3a0UL, (void *)static_cast<void (*)()>(&thunk_0x3ca3a0__0x3ca3a0));
