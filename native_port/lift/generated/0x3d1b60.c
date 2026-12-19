#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_free @ 0x3d1b60

void thunk_0x3d1b60__0x3d1b60(void);
void thunk_0x3d1b60__0x3d1b60(void)

{
  lift_icall((void *)&PTR_png_free_00bbc640);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d1b60(0x2d1b60UL, (void *)static_cast<void (*)()>(&thunk_0x3d1b60__0x3d1b60));
