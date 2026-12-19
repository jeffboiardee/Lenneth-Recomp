#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_rowbytes @ 0x3d1950

void thunk_0x3d1950__0x3d1950(void);
void thunk_0x3d1950__0x3d1950(void)

{
  lift_icall((void *)&PTR_png_get_rowbytes_00bbc538);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1950(0x2d1950UL, (void *)static_cast<void (*)()>(&thunk_0x3d1950__0x3d1950));
