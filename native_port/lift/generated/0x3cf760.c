#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_error @ 0x3cf760

void thunk_0x3cf760__0x3cf760(void);
void thunk_0x3cf760__0x3cf760(void)

{
  lift_icall((void *)&PTR_png_error_00bbb440);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cf760(0x2cf760UL, (void *)static_cast<void (*)()>(&thunk_0x3cf760__0x3cf760));
