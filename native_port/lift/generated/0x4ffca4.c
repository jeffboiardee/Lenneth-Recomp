#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AfxGetBios @ 0x4ffca4

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* AfxGetBios() */

undefined8 AfxGetBios(void)

{
  return *(undefined8 *)lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
}


static lift_fn_register lift_reg_AfxGetBios(0x3ffca4UL, (void *)static_cast<undefined8 (*)()>(&AfxGetBios));
