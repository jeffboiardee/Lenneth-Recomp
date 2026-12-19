#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_2pass_quantizer @ 0x3c1950

void thunk_0x3c1950__0x3c1950(void);
void thunk_0x3c1950__0x3c1950(void)

{
  lift_icall((void *)&PTR_jinit_2pass_quantizer_00bb4538);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c1950(0x2c1950UL, (void *)static_cast<void (*)()>(&thunk_0x3c1950__0x3c1950));
