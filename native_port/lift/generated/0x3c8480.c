#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_mem_fn @ 0x3c8480

void thunk_0x3c8480__0x3c8480(void);
void thunk_0x3c8480__0x3c8480(void)

{
  lift_icall((void *)&PTR_png_set_mem_fn_00bb7ad0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c8480(0x2c8480UL, (void *)static_cast<void (*)()>(&thunk_0x3c8480__0x3c8480));
