#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_sCAL_s @ 0x3bd7f0

void thunk_0x3bd7f0__0x3bd7f0(void);
void thunk_0x3bd7f0__0x3bd7f0(void)

{
  lift_icall((void *)&PTR_png_set_sCAL_s_00bb2488);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bd7f0(0x2bd7f0UL, (void *)static_cast<void (*)()>(&thunk_0x3bd7f0__0x3bd7f0));
