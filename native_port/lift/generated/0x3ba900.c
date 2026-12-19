#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_color_type @ 0x3ba900

void thunk_0x3ba900__0x3ba900(void);
void thunk_0x3ba900__0x3ba900(void)

{
  lift_icall((void *)&PTR_png_get_color_type_00bb0d10);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ba900(0x2ba900UL, (void *)static_cast<void (*)()>(&thunk_0x3ba900__0x3ba900));
