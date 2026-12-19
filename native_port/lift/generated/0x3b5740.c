#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_create_info_struct @ 0x3b5740

void thunk_0x3b5740__0x3b5740(void);
void thunk_0x3b5740__0x3b5740(void)

{
  lift_icall((void *)&PTR_png_create_info_struct_00bae430);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5740(0x2b5740UL, (void *)static_cast<void (*)()>(&thunk_0x3b5740__0x3b5740));
