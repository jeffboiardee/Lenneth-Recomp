#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_icc_check_header @ 0x3d1390

void thunk_0x3d1390__0x3d1390(void);
void thunk_0x3d1390__0x3d1390(void)

{
  lift_icall((void *)&PTR_png_icc_check_header_00bbc258);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1390(0x2d1390UL, (void *)static_cast<void (*)()>(&thunk_0x3d1390__0x3d1390));
