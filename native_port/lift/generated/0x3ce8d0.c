#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_destroy_info_struct @ 0x3ce8d0

void thunk_0x3ce8d0__0x3ce8d0(void);
void thunk_0x3ce8d0__0x3ce8d0(void)

{
  lift_icall((void *)&PTR_png_destroy_info_struct_00bbacf8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce8d0(0x2ce8d0UL, (void *)static_cast<void (*)()>(&thunk_0x3ce8d0__0x3ce8d0));
