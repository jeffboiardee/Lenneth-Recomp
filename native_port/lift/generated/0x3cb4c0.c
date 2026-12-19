#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_iCCP @ 0x3cb4c0

void thunk_0x3cb4c0__0x3cb4c0(void);
void thunk_0x3cb4c0__0x3cb4c0(void)

{
  lift_icall((void *)&PTR_png_handle_iCCP_00bb92f0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb4c0(0x2cb4c0UL, (void *)static_cast<void (*)()>(&thunk_0x3cb4c0__0x3cb4c0));
