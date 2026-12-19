#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_zTXt @ 0x3d2480

void thunk_0x3d2480__0x3d2480(void);
void thunk_0x3d2480__0x3d2480(void)

{
  lift_icall((void *)&PTR_png_handle_zTXt_00bbcad0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d2480(0x2d2480UL, (void *)static_cast<void (*)()>(&thunk_0x3d2480__0x3d2480));
