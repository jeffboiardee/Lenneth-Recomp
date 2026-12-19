#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// purgeCachedData @ 0x3beba0

void thunk_0x3beba0(void)

{
  lift_icall((void *)&PTR_purgeCachedData_00bb2e60);
  return;
}


static lift_fn_register lift_reg_thunk_0x3beba0(0x2beba0UL, (void *)static_cast<void (*)()>(&thunk_0x3beba0));
