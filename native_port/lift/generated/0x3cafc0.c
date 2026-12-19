#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccArrayFree @ 0x3cafc0

void thunk_0x3cafc0(_ccArray **param_1)

{
  lift_icall((void *)&PTR_ccArrayFree_00bb9070, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cafc0(0x2cafc0UL, (void *)static_cast<void (*)(_ccArray **)>(&thunk_0x3cafc0));
