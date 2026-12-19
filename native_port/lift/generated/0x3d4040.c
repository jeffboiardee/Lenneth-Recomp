#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_pCAL @ 0x3d4040

void thunk_0x3d4040__0x3d4040(void);
void thunk_0x3d4040__0x3d4040(void)

{
  lift_icall((void *)&PTR_png_set_pCAL_00bbd8b0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4040(0x2d4040UL, (void *)static_cast<void (*)()>(&thunk_0x3d4040__0x3d4040));
