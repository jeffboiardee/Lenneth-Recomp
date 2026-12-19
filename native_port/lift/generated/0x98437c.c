#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_destroy_decompress @ 0x98437c

void thunk_0x98437c__0x98437c(void);
void thunk_0x98437c__0x98437c(void)

{
  lift_icall((void *)&PTR_jpeg_destroy_00bb3e18);
  return;
}


static lift_fn_register lift_reg_thunk_0x98437c(0x88437cUL, (void *)static_cast<void (*)()>(&thunk_0x98437c__0x98437c));
