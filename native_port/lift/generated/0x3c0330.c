#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_benign_error @ 0x3c0330

void thunk_0x3c0330__0x3c0330(void);
void thunk_0x3c0330__0x3c0330(void)

{
  lift_icall((void *)&PTR_png_chunk_benign_error_00bb3a28);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0330(0x2c0330UL, (void *)static_cast<void (*)()>(&thunk_0x3c0330__0x3c0330));
