#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_sig_cmp @ 0x3b6a70

void thunk_0x3b6a70__0x3b6a70(void);
void thunk_0x3b6a70__0x3b6a70(void)

{
  lift_icall((void *)&PTR_png_sig_cmp_00baedc8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6a70(0x2b6a70UL, (void *)static_cast<void (*)()>(&thunk_0x3b6a70__0x3b6a70));
