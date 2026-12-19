#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// unzOpen @ 0x3c5300

void thunk_0x3c5300(char *param_1)

{
  lift_icall((void *)&PTR_unzOpen_00bb6210, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c5300(0x2c5300UL, (void *)static_cast<void (*)(char *)>(&thunk_0x3c5300));
