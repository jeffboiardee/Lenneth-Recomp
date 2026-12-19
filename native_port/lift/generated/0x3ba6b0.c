#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_destroy_read_struct @ 0x3ba6b0

void thunk_0x3ba6b0__0x3ba6b0(void);
void thunk_0x3ba6b0__0x3ba6b0(void)

{
  lift_icall((void *)&PTR_png_destroy_read_struct_00bb0be8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba6b0(0x2ba6b0UL, (void *)static_cast<void (*)()>(&thunk_0x3ba6b0__0x3ba6b0));
