#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_get_small @ 0x3c7410

void thunk_0x3c7410__0x3c7410(void);
void thunk_0x3c7410__0x3c7410(void)

{
  lift_icall((void *)&PTR_jpeg_get_small_00bb7298);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c7410(0x2c7410UL, (void *)static_cast<void (*)()>(&thunk_0x3c7410__0x3c7410));
