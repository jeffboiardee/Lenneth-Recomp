#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_set_rgb_coefficients @ 0x3b9300

void thunk_0x3b9300__0x3b9300(void);
void thunk_0x3b9300__0x3b9300(void)

{
  lift_icall((void *)&PTR_png_colorspace_set_rgb_coefficients_00bb0210);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b9300(0x2b9300UL, (void *)static_cast<void (*)()>(&thunk_0x3b9300__0x3b9300));
