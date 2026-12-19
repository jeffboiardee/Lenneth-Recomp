#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_palette_to_rgb @ 0x3d1200

void thunk_0x3d1200__0x3d1200(void);
void thunk_0x3d1200__0x3d1200(void)

{
  lift_icall((void *)&PTR_png_set_palette_to_rgb_00bbc190);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1200(0x2d1200UL, (void *)static_cast<void (*)()>(&thunk_0x3d1200__0x3d1200));
