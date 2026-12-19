#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateReset2 @ 0x3cd150

void thunk_0x3cd150__0x3cd150(void);
void thunk_0x3cd150__0x3cd150(void)

{
  lift_icall((void *)&PTR_inflateReset2_00bba138);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd150(0x2cd150UL, (void *)static_cast<void (*)()>(&thunk_0x3cd150__0x3cd150));
