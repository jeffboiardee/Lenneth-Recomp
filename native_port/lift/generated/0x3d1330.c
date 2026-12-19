#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_icc_check_length @ 0x3d1330

void thunk_0x3d1330__0x3d1330(void);
void thunk_0x3d1330__0x3d1330(void)

{
  lift_icall((void *)&PTR_png_icc_check_length_00bbc228);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1330(0x2d1330UL, (void *)static_cast<void (*)()>(&thunk_0x3d1330__0x3d1330));
