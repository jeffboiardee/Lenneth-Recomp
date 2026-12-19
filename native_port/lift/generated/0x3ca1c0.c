#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getInstance @ 0x3ca1c0

void thunk_0x3ca1c0(void)

{
  lift_icall((void *)&PTR_getInstance_00bb8970);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ca1c0(0x2ca1c0UL, (void *)static_cast<void (*)()>(&thunk_0x3ca1c0));
