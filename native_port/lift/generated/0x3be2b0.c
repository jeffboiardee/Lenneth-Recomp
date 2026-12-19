#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_colorspace_set_gamma @ 0x3be2b0

void thunk_0x3be2b0__0x3be2b0(void);
void thunk_0x3be2b0__0x3be2b0(void)

{
  lift_icall((void *)&PTR_png_colorspace_set_gamma_00bb29e8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be2b0(0x2be2b0UL, (void *)static_cast<void (*)()>(&thunk_0x3be2b0__0x3be2b0));
