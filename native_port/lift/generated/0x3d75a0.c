#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_PLTE @ 0x3d75a0

void thunk_0x3d75a0__0x3d75a0(void);
void thunk_0x3d75a0__0x3d75a0(void)

{
  lift_icall((void *)&PTR_png_set_PLTE_00bbf360);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d75a0(0x2d75a0UL, (void *)static_cast<void (*)()>(&thunk_0x3d75a0__0x3d75a0));
