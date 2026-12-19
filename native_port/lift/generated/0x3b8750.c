#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_iTXt @ 0x3b8750

void thunk_0x3b8750__0x3b8750(void);
void thunk_0x3b8750__0x3b8750(void)

{
  lift_icall((void *)&PTR_png_handle_iTXt_00bafc38);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8750(0x2b8750UL, (void *)static_cast<void (*)()>(&thunk_0x3b8750__0x3b8750));
