#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_report @ 0x3b58d0

void thunk_0x3b58d0__0x3b58d0(void);
void thunk_0x3b58d0__0x3b58d0(void)

{
  lift_icall((void *)&PTR_png_chunk_report_00bae4f8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b58d0(0x2b58d0UL, (void *)static_cast<void (*)()>(&thunk_0x3b58d0__0x3b58d0));
