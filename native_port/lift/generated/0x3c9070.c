#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateResetKeep @ 0x3c9070

void thunk_0x3c9070__0x3c9070(void);
void thunk_0x3c9070__0x3c9070(void)

{
  lift_icall((void *)&PTR_inflateResetKeep_00bb80c8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c9070(0x2c9070UL, (void *)static_cast<void (*)()>(&thunk_0x3c9070__0x3c9070));
