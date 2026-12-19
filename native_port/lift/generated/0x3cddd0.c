#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inflateReset @ 0x3cddd0

void thunk_0x3cddd0__0x3cddd0(void);
void thunk_0x3cddd0__0x3cddd0(void)

{
  lift_icall((void *)&PTR_inflateReset_00bba778);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cddd0(0x2cddd0UL, (void *)static_cast<void (*)()>(&thunk_0x3cddd0__0x3cddd0));
