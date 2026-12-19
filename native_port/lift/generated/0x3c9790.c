#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccArrayContainsObject @ 0x3c9790

void thunk_0x3c9790(_ccArray *param_1,Ref *param_2)

{
  lift_icall((void *)&PTR_ccArrayContainsObject_00bb8458, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c9790(0x2c9790UL, (void *)static_cast<void (*)(_ccArray *, Ref *)>(&thunk_0x3c9790));
