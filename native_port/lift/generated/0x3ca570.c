#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_get_image_width @ 0x3ca570

void thunk_0x3ca570__0x3ca570(void);
void thunk_0x3ca570__0x3ca570(void)

{
  lift_icall((void *)&PTR_png_get_image_width_00bb8b48);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca570(0x2ca570UL, (void *)static_cast<void (*)()>(&thunk_0x3ca570__0x3ca570));
