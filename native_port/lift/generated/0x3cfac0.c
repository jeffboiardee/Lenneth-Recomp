#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccArrayRemoveAllObjects @ 0x3cfac0

void thunk_0x3cfac0(_ccArray *param_1)

{
  lift_icall((void *)&PTR_ccArrayRemoveAllObjects_00bbb5f0, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cfac0(0x2cfac0UL, (void *)static_cast<void (*)(_ccArray *)>(&thunk_0x3cfac0));
