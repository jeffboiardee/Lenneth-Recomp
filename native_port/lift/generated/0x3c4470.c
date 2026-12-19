#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// enableVertexAttribs @ 0x3c4470

void thunk_0x3c4470(uint param_1)

{
  lift_icall((void *)&PTR_enableVertexAttribs_00bb5ac8, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c4470(0x2c4470UL, (void *)static_cast<void (*)(uint)>(&thunk_0x3c4470));
