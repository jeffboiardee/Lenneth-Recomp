#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_tRNS @ 0x3c5250

void thunk_0x3c5250__0x3c5250(void);
void thunk_0x3c5250__0x3c5250(void)

{
  lift_icall((void *)&PTR_png_set_tRNS_00bb61b8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5250(0x2c5250UL, (void *)static_cast<void (*)()>(&thunk_0x3c5250__0x3c5250));
