#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_uint_31 @ 0x3b9820

void thunk_0x3b9820__0x3b9820(void);
void thunk_0x3b9820__0x3b9820(void)

{
  lift_icall((void *)&PTR_png_get_uint_31_00bb04a0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9820(0x2b9820UL, (void *)static_cast<void (*)()>(&thunk_0x3b9820__0x3b9820));
