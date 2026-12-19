#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_read_interlace @ 0x3d7fe0

void thunk_0x3d7fe0__0x3d7fe0(void);
void thunk_0x3d7fe0__0x3d7fe0(void)

{
  lift_icall((void *)&PTR_png_do_read_interlace_00bbf880);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7fe0(0x2d7fe0UL, (void *)static_cast<void (*)()>(&thunk_0x3d7fe0__0x3d7fe0));
