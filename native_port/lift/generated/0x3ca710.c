#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_user_version_check @ 0x3ca710

void thunk_0x3ca710__0x3ca710(void);
void thunk_0x3ca710__0x3ca710(void)

{
  lift_icall((void *)&PTR_png_user_version_check_00bb8c18);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca710(0x2ca710UL, (void *)static_cast<void (*)()>(&thunk_0x3ca710__0x3ca710));
