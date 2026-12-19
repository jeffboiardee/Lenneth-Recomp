#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_data @ 0x3b9df0

void thunk_0x3b9df0__0x3b9df0(void);
void thunk_0x3b9df0__0x3b9df0(void)

{
  lift_icall((void *)&PTR_png_read_data_00bb0788);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9df0(0x2b9df0UL, (void *)static_cast<void (*)()>(&thunk_0x3b9df0__0x3b9df0));
