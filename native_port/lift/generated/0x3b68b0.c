#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_info @ 0x3b68b0

void thunk_0x3b68b0__0x3b68b0(void);
void thunk_0x3b68b0__0x3b68b0(void)

{
  lift_icall((void *)&PTR_png_read_info_00baece8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b68b0(0x2b68b0UL, (void *)static_cast<void (*)()>(&thunk_0x3b68b0__0x3b68b0));
