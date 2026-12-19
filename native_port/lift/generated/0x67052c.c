#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x67052c

/* jun_initvars_init() */

extern "C" void jun_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_jun_ball_00bc4f88, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_jun_kido_00bc3c58, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_jun_r_00bc1f88, 0, 8);
  *(undefined2 *)lift_load(&PTR_final_sleep_00bbffd0, 0, 8) = 0;
  *(undefined2 *)puVar3 = 0;
  *(undefined2 *)puVar2 = 0;
  *(undefined2 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_jun_initvars_init(0x57052cUL, (void *)static_cast<void (*)()>(&jun_initvars_init));
