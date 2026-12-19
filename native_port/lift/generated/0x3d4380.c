#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_hIST @ 0x3d4380

void thunk_0x3d4380__0x3d4380(void);
void thunk_0x3d4380__0x3d4380(void)

{
  lift_icall((void *)&PTR_png_set_hIST_00bbda50);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d4380(0x2d4380UL, (void *)static_cast<void (*)()>(&thunk_0x3d4380__0x3d4380));
