#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_check_chunk_name @ 0x3c27a0

void thunk_0x3c27a0__0x3c27a0(void);
void thunk_0x3c27a0__0x3c27a0(void)

{
  lift_icall((void *)&PTR_png_check_chunk_name_00bb4c60);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c27a0(0x2c27a0UL, (void *)static_cast<void (*)()>(&thunk_0x3c27a0__0x3c27a0));
