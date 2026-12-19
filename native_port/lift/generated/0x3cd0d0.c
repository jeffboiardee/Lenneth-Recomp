#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_end @ 0x3cd0d0

void thunk_0x3cd0d0__0x3cd0d0(void);
void thunk_0x3cd0d0__0x3cd0d0(void)

{
  lift_icall((void *)&PTR_png_read_end_00bba0f8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd0d0(0x2cd0d0UL, (void *)static_cast<void (*)()>(&thunk_0x3cd0d0__0x3cd0d0));
