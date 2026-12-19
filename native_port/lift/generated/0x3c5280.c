#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_free_small @ 0x3c5280

void thunk_0x3c5280__0x3c5280(void);
void thunk_0x3c5280__0x3c5280(void)

{
  lift_icall((void *)&PTR_jpeg_free_small_00bb61d0);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5280(0x2c5280UL, (void *)static_cast<void (*)()>(&thunk_0x3c5280__0x3c5280));
