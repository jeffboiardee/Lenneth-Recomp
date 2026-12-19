#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_row @ 0x3b5c40

void thunk_0x3b5c40__0x3b5c40(void);
void thunk_0x3b5c40__0x3b5c40(void)

{
  lift_icall((void *)&PTR_png_read_row_00bae6b0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5c40(0x2b5c40UL, (void *)static_cast<void (*)()>(&thunk_0x3b5c40__0x3b5c40));
