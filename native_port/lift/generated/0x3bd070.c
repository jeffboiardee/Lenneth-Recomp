#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_icc_check_tag_table @ 0x3bd070

void thunk_0x3bd070__0x3bd070(void);
void thunk_0x3bd070__0x3bd070(void)

{
  lift_icall((void *)&PTR_png_icc_check_tag_table_00bb20c8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bd070(0x2bd070UL, (void *)static_cast<void (*)()>(&thunk_0x3bd070__0x3bd070));
