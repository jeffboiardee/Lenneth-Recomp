#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// destroyInstance @ 0x3cb810

void thunk_0x3cb810(void)

{
  lift_icall((void *)&PTR_destroyInstance_00bb9498);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb810(0x2cb810UL, (void *)static_cast<void (*)()>(&thunk_0x3cb810));
