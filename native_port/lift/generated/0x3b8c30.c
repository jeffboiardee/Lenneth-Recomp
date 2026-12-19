#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// useProgram @ 0x3b8c30

void thunk_0x3b8c30(uint param_1)

{
  lift_icall((void *)&PTR_useProgram_00bafea8, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b8c30(0x2b8c30UL, (void *)static_cast<void (*)(uint)>(&thunk_0x3b8c30));
