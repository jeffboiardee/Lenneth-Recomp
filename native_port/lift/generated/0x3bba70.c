#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_filter_row @ 0x3bba70

void thunk_0x3bba70__0x3bba70(void);
void thunk_0x3bba70__0x3bba70(void)

{
  lift_icall((void *)&PTR_png_read_filter_row_00bb15c8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bba70(0x2bba70UL, (void *)static_cast<void (*)()>(&thunk_0x3bba70__0x3bba70));
