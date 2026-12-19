#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_read_transformations @ 0x3b6980

void thunk_0x3b6980__0x3b6980(void);
void thunk_0x3b6980__0x3b6980(void)

{
  lift_icall((void *)&PTR_png_do_read_transformations_00baed50);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b6980(0x2b6980UL, (void *)static_cast<void (*)()>(&thunk_0x3b6980__0x3b6980));
