#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GoShopping @ 0x421f54

/* CVPDataBase_GoShopping(int) */

int CVPDataBase_GoShopping(int param_1)

{
  return param_1;
}


static lift_fn_register lift_reg_CVPDataBase_GoShopping(0x321f54UL, (void *)static_cast<int (*)(int)>(&CVPDataBase_GoShopping));
