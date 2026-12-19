#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_interlace_handling @ 0x3d35e0

void thunk_0x3d35e0__0x3d35e0(void);
void thunk_0x3d35e0__0x3d35e0(void)

{
  lift_icall((void *)&PTR_png_set_interlace_handling_00bbd380);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d35e0(0x2d35e0UL, (void *)static_cast<void (*)()>(&thunk_0x3d35e0__0x3d35e0));
