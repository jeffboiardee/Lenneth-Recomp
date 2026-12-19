#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// deleteProgram @ 0x3bce00

void thunk_0x3bce00(uint param_1)

{
  lift_icall((void *)&PTR_deleteProgram_00bb1f90, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bce00(0x2bce00UL, (void *)static_cast<void (*)(uint)>(&thunk_0x3bce00));
