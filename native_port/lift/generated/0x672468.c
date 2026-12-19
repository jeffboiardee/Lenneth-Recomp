#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x672468

/* kaciel_initvars_init() */

extern "C" void kaciel_initvars_init(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_ksl_balltime_00bc3338, 0, 8);
  DAT_00d52b68 = 0;
  *(uint32_t *)&DAT_00d52b6c = (uint32_t)(0);
  *(undefined4 *)lift_load(&PTR_fksl_ball_00bc0c10, 0, 8) = 0;
  *(undefined4 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_kaciel_initvars_init(0x572468UL, (void *)static_cast<void (*)()>(&kaciel_initvars_init));
