#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccNextPOT @ 0x3ce6e0

void thunk_0x3ce6e0(int param_1)

{
  lift_icall((void *)&PTR_ccNextPOT_00bbac00, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3ce6e0(0x2ce6e0UL, (void *)static_cast<void (*)(int)>(&thunk_0x3ce6e0));
