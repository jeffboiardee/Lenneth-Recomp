#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_free_default @ 0x3ccaa0

void thunk_0x3ccaa0__0x3ccaa0(void);
void thunk_0x3ccaa0__0x3ccaa0(void)

{
  lift_icall((void *)&PTR_png_free_default_00bb9de0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ccaa0(0x2ccaa0UL, (void *)static_cast<void (*)()>(&thunk_0x3ccaa0__0x3ccaa0));
