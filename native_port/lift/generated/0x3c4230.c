#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// thunk_0x3c4230 @ 0x3c4230

void thunk_0x3c4230(char *param_1)

{
  lift_icall((void *)&PTR__getClassID_00bb59a8, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c4230(0x2c4230UL, (void *)static_cast<void (*)(char *)>(&thunk_0x3c4230));
