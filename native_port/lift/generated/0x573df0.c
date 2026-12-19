#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x573df0

/* FldMapPic_initvars_init() */

extern "C" void FldMapPic_initvars_init(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc2cf0, 0, 8);
  free(*(void **)lift_load(&PTR_s_instance_00bc2cf0, 0, 8));
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_FldMapPic_initvars_init(0x473df0UL, (void *)static_cast<void (*)()>(&FldMapPic_initvars_init));
