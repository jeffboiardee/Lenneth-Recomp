#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x3cd290

void thunk_0x3cd290(void)

{
  lift_icall((void *)&PTR_destroyInstance_00bba1d8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd290(0x2cd290UL, (void *)static_cast<void (*)()>(&thunk_0x3cd290));
