#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setProjection @ 0x3b7610

void __thiscall thunk_0x3b7610(void)

{
  lift_icall((void *)&PTR_setProjection_00baf398);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b7610(0x2b7610UL, (void *)static_cast<void (*)()>(&thunk_0x3b7610));
