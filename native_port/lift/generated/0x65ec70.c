#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x65ec70

/* eimy2_initvars_init() */

extern "C" void eimy2_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_dr_red_00bc4f40, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_dr_zan_cnt_00bc4400, 0, 8);
  *(undefined8 *)lift_load(&PTR_pEimyMem_00bc5d60, 0, 8) = 0;
  *(undefined4 *)puVar1 = 0;
  *(undefined8 *)puVar2 = 0;
  *(undefined8 *)(puVar2 + 8) = 0;
  *(undefined4 *)(puVar2 + 0x10) = 0;
  return;
}


static lift_fn_register lift_reg_eimy2_initvars_init(0x55ec70UL, (void *)static_cast<void (*)()>(&eimy2_initvars_init));
