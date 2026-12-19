#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setType @ 0x5030d8

/* setType(CAMPCOMMANDDATA*) */

void setType(CAMPCOMMANDDATA *param_1)

{
  *(CAMPCOMMANDDATA **)lift_load(&PTR_CommandData_00bc1298, 0, 8) = param_1;
  return;
}


static lift_fn_register lift_reg_setType(0x4030d8UL, (void *)static_cast<void (*)(CAMPCOMMANDDATA *)>(&setType));
