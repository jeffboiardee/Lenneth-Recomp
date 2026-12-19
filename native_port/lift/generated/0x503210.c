#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x503210

/* CTCFWin_initvars_init() */

extern "C" void CTCFWin_initvars_init(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_CommandData_00bc1298, 0, 8);
  *(undefined8 *)lift_load(&PTR_CommandData_00bc3df8, 0, 8) = 0;
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_CTCFWin_initvars_init(0x403210UL, (void *)static_cast<void (*)()>(&CTCFWin_initvars_init));
