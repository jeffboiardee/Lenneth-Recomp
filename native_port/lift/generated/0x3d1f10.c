#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_crc_read @ 0x3d1f10

void thunk_0x3d1f10__0x3d1f10(void);
void thunk_0x3d1f10__0x3d1f10(void)

{
  lift_icall((void *)&PTR_png_crc_read_00bbc818);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1f10(0x2d1f10UL, (void *)static_cast<void (*)()>(&thunk_0x3d1f10__0x3d1f10));
