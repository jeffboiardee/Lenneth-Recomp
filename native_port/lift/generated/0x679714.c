#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x679714

/* rusio_initvars_init() */

extern "C" void rusio_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_enemy_weight_00bc5a60, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_ru_tzoom_00bc5860, 0, 8);
  puVar4 = (decltype(puVar4))lift_load(&PTR_ru_czoom_00bc4de8, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_ru_ccamy_00bc2fa0, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_timer_set_wait2_00bc1538, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_ru_tcamy_00bc12f8, 0, 8);
  *(undefined4 *)lift_load(&PTR_timer_set_wait_00bc1990, 0, 8) = 0;
  *(undefined4 *)puVar2 = 0;
  *(undefined4 *)puVar6 = 0;
  *(undefined4 *)puVar4 = 0;
  *(undefined4 *)puVar5 = 0;
  *(undefined4 *)puVar3 = 0;
  *(undefined4 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_rusio_initvars_init(0x579714UL, (void *)static_cast<void (*)()>(&rusio_initvars_init));
