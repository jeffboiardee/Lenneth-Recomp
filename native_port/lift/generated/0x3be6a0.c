#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindVAO @ 0x3be6a0

void thunk_0x3be6a0(uint param_1)

{
  lift_icall((void *)&PTR_bindVAO_00bb2be0, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be6a0(0x2be6a0UL, (void *)static_cast<void (*)(uint)>(&thunk_0x3be6a0));
