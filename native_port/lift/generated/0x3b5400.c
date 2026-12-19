#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_error_fn @ 0x3b5400

void thunk_0x3b5400__0x3b5400(void);
void thunk_0x3b5400__0x3b5400(void)

{
  lift_icall((void *)&PTR_png_set_error_fn_00bae290);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b5400(0x2b5400UL, (void *)static_cast<void (*)()>(&thunk_0x3b5400__0x3b5400));
