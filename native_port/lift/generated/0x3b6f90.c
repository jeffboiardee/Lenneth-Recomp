#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_tRNS_to_alpha @ 0x3b6f90

void thunk_0x3b6f90__0x3b6f90(void);
void thunk_0x3b6f90__0x3b6f90(void)

{
  lift_icall((void *)&PTR_png_set_tRNS_to_alpha_00baf058);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6f90(0x2b6f90UL, (void *)static_cast<void (*)()>(&thunk_0x3b6f90__0x3b6f90));
