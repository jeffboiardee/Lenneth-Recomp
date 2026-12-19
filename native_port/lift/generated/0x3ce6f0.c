#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_image @ 0x3ce6f0

void thunk_0x3ce6f0__0x3ce6f0(void);
void thunk_0x3ce6f0__0x3ce6f0(void)

{
  lift_icall((void *)&PTR_png_read_image_00bbac08);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce6f0(0x2ce6f0UL, (void *)static_cast<void (*)()>(&thunk_0x3ce6f0__0x3ce6f0));
