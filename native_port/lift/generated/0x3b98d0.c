#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// purgeCachedData @ 0x3b98d0

void thunk_0x3b98d0(void)

{
  lift_icall((void *)&PTR_purgeCachedData_00bb04f8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b98d0(0x2b98d0UL, (void *)static_cast<void (*)()>(&thunk_0x3b98d0));
