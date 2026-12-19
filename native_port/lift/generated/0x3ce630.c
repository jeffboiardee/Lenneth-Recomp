#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_read_transform_info @ 0x3ce630

void thunk_0x3ce630__0x3ce630(void);
void thunk_0x3ce630__0x3ce630(void)

{
  lift_icall((void *)&PTR_png_read_transform_info_00bbaba8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce630(0x2ce630UL, (void *)static_cast<void (*)()>(&thunk_0x3ce630__0x3ce630));
