#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_IDAT_data @ 0x3d0440

void thunk_0x3d0440__0x3d0440(void);
void thunk_0x3d0440__0x3d0440(void)

{
  lift_icall((void *)&PTR_png_read_IDAT_data_00bbbab0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d0440(0x2d0440UL, (void *)static_cast<void (*)()>(&thunk_0x3d0440__0x3d0440));
