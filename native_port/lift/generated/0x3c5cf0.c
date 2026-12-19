#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_unknown_chunks @ 0x3c5cf0

void thunk_0x3c5cf0__0x3c5cf0(void);
void thunk_0x3c5cf0__0x3c5cf0(void)

{
  lift_icall((void *)&PTR_png_set_unknown_chunks_00bb6708);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5cf0(0x2c5cf0UL, (void *)static_cast<void (*)()>(&thunk_0x3c5cf0__0x3c5cf0));
