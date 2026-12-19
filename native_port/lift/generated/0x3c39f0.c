#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_image_height @ 0x3c39f0

void thunk_0x3c39f0__0x3c39f0(void);
void thunk_0x3c39f0__0x3c39f0(void)

{
  lift_icall((void *)&PTR_png_get_image_height_00bb5588);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c39f0(0x2c39f0UL, (void *)static_cast<void (*)()>(&thunk_0x3c39f0__0x3c39f0));
