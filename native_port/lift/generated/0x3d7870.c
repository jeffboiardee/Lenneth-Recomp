#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sCAL @ 0x3d7870

void thunk_0x3d7870__0x3d7870(void);
void thunk_0x3d7870__0x3d7870(void)

{
  lift_icall((void *)&PTR_png_handle_sCAL_00bbf4c8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d7870(0x2d7870UL, (void *)static_cast<void (*)()>(&thunk_0x3d7870__0x3d7870));
