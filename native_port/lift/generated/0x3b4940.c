#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_init_read_transformations @ 0x3b4940

void thunk_0x3b4940__0x3b4940(void);
void thunk_0x3b4940__0x3b4940(void)

{
  lift_icall((void *)&PTR_png_init_read_transformations_00badd30);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b4940(0x2b4940UL, (void *)static_cast<void (*)()>(&thunk_0x3b4940__0x3b4940));
