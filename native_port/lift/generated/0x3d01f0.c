#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_update_info @ 0x3d01f0

void thunk_0x3d01f0__0x3d01f0(void);
void thunk_0x3d01f0__0x3d01f0(void)

{
  lift_icall((void *)&PTR_png_read_update_info_00bbb988);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d01f0(0x2d01f0UL, (void *)static_cast<void (*)()>(&thunk_0x3d01f0__0x3d01f0));
