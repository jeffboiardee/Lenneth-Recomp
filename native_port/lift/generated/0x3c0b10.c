#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_destroy @ 0x3c0b10

void thunk_0x3c0b10__0x3c0b10(void);
void thunk_0x3c0b10__0x3c0b10(void)

{
  lift_icall((void *)&PTR_jpeg_destroy_00bb3e18);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0b10(0x2c0b10UL, (void *)static_cast<void (*)()>(&thunk_0x3c0b10__0x3c0b10));
