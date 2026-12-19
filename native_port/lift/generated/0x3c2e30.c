#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_longjmp @ 0x3c2e30

void thunk_0x3c2e30__0x3c2e30(void);
void thunk_0x3c2e30__0x3c2e30(void)

{
  lift_icall((void *)&PTR_png_longjmp_00bb4fa8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2e30(0x2c2e30UL, (void *)static_cast<void (*)()>(&thunk_0x3c2e30__0x3c2e30));
