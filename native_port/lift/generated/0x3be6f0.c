#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_error @ 0x3be6f0

void thunk_0x3be6f0__0x3be6f0(void);
void thunk_0x3be6f0__0x3be6f0(void)

{
  lift_icall((void *)&PTR_png_chunk_error_00bb2c08);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be6f0(0x2be6f0UL, (void *)static_cast<void (*)()>(&thunk_0x3be6f0__0x3be6f0));
