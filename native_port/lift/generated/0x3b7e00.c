#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_malloc @ 0x3b7e00

void thunk_0x3b7e00__0x3b7e00(void);
void thunk_0x3b7e00__0x3b7e00(void)

{
  lift_icall((void *)&PTR_png_malloc_00baf790);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7e00(0x2b7e00UL, (void *)static_cast<void (*)()>(&thunk_0x3b7e00__0x3b7e00));
