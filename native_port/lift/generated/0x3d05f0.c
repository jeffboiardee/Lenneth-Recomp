#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc_base @ 0x3d05f0

void thunk_0x3d05f0__0x3d05f0(void);
void thunk_0x3d05f0__0x3d05f0(void)

{
  lift_icall((void *)&PTR_png_malloc_base_00bbbb88);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d05f0(0x2d05f0UL, (void *)static_cast<void (*)()>(&thunk_0x3d05f0__0x3d05f0));
