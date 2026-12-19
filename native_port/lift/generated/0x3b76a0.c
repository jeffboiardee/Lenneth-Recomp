#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sBIT @ 0x3b76a0

void thunk_0x3b76a0__0x3b76a0(void);
void thunk_0x3b76a0__0x3b76a0(void)

{
  lift_icall((void *)&PTR_png_handle_sBIT_00baf3e0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b76a0(0x2b76a0UL, (void *)static_cast<void (*)()>(&thunk_0x3b76a0__0x3b76a0));
