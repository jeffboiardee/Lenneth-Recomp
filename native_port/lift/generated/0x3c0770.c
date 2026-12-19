#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x3c0770

void thunk_0x3c0770(void)

{
  lift_icall((void *)&PTR_destroyInstance_00bb3c48);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c0770(0x2c0770UL, (void *)static_cast<void (*)()>(&thunk_0x3c0770));
