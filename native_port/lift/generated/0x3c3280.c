#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_combine_row @ 0x3c3280

void thunk_0x3c3280__0x3c3280(void);
void thunk_0x3c3280__0x3c3280(void)

{
  lift_icall((void *)&PTR_png_combine_row_00bb51d0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3280(0x2c3280UL, (void *)static_cast<void (*)()>(&thunk_0x3c3280__0x3c3280));
