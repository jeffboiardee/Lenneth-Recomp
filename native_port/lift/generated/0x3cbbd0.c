#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_chunk_warning @ 0x3cbbd0

void thunk_0x3cbbd0__0x3cbbd0(void);
void thunk_0x3cbbd0__0x3cbbd0(void)

{
  lift_icall((void *)&PTR_png_chunk_warning_00bb9678);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cbbd0(0x2cbbd0UL, (void *)static_cast<void (*)()>(&thunk_0x3cbbd0__0x3cbbd0));
