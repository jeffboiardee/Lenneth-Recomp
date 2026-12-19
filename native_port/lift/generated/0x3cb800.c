#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_tRNS @ 0x3cb800

void thunk_0x3cb800__0x3cb800(void);
void thunk_0x3cb800__0x3cb800(void)

{
  lift_icall((void *)&PTR_png_handle_tRNS_00bb9490);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb800(0x2cb800UL, (void *)static_cast<void (*)()>(&thunk_0x3cb800__0x3cb800));
