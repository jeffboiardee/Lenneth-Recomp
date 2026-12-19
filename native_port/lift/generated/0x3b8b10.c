#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_CreateDecompress @ 0x3b8b10

void thunk_0x3b8b10__0x3b8b10(void);
void thunk_0x3b8b10__0x3b8b10(void)

{
  lift_icall((void *)&PTR_jpeg_CreateDecompress_00bafe18);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8b10(0x2b8b10UL, (void *)static_cast<void (*)()>(&thunk_0x3b8b10__0x3b8b10));
