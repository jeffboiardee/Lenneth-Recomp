#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_get_large @ 0x3c2190

void thunk_0x3c2190__0x3c2190(void);
void thunk_0x3c2190__0x3c2190(void)

{
  lift_icall((void *)&PTR_jpeg_get_large_00bb4958);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c2190(0x2c2190UL, (void *)static_cast<void (*)()>(&thunk_0x3c2190__0x3c2190));
