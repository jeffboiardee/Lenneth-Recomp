#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_zfree @ 0x9507d4

void thunk_0x9507d4__0x9507d4(void);
void thunk_0x9507d4__0x9507d4(void)

{
  lift_icall((void *)&PTR_png_free_00bbc640);
  return;
}


static lift_fn_register lift_reg_thunk_0x9507d4(0x8507d4UL, (void *)static_cast<void (*)()>(&thunk_0x9507d4__0x9507d4));
