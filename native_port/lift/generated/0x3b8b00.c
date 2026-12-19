#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_set_sRGB @ 0x3b8b00

void thunk_0x3b8b00__0x3b8b00(void);
void thunk_0x3b8b00__0x3b8b00(void)

{
  lift_icall((void *)&PTR_png_colorspace_set_sRGB_00bafe10);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8b00(0x2b8b00UL, (void *)static_cast<void (*)()>(&thunk_0x3b8b00__0x3b8b00));
