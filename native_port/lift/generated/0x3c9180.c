#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_calloc @ 0x3c9180

void thunk_0x3c9180__0x3c9180(void);
void thunk_0x3c9180__0x3c9180(void)

{
  lift_icall((void *)&PTR_png_calloc_00bb8150);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c9180(0x2c9180UL, (void *)static_cast<void (*)()>(&thunk_0x3c9180__0x3c9180));
