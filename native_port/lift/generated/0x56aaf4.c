#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x56aaf4

/* Controll_initvars_init() */

extern "C" void Controll_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_Ctrl2_00bc5258, 0, 8);
  *(undefined8 *)lift_load(&PTR_Ctrl1_00bc5eb0, 0, 8) = 0;
  *(undefined8 *)(puVar2 + 8) = 0;
  *(undefined8 *)(puVar2 + 0x10) = 0;
  *(undefined8 *)(puVar1 + 8) = 0;
  *(undefined8 *)(puVar1 + 0x10) = 0;
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_Controll_initvars_init(0x46aaf4UL, (void *)static_cast<void (*)()>(&Controll_initvars_init));
