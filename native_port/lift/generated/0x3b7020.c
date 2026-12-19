#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_strip_16 @ 0x3b7020

void thunk_0x3b7020__0x3b7020(void);
void thunk_0x3b7020__0x3b7020(void)

{
  lift_icall((void *)&PTR_png_set_strip_16_00baf0a0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7020(0x2b7020UL, (void *)static_cast<void (*)()>(&thunk_0x3b7020__0x3b7020));
