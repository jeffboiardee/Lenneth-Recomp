#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x697930

/* meteo_initvars_init() */

extern "C" void meteo_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_se_fade_00bc47d0, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_fall_se_00bc1368, 0, 8);
  *(undefined4 *)lift_load(&PTR_up_se_00bc33d0, 0, 8) = 0;
  *(undefined2 *)puVar2 = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined8 *)(puVar1 + 8) = 0;
  return;
}


static lift_fn_register lift_reg_meteo_initvars_init(0x597930UL, (void *)static_cast<void (*)()>(&meteo_initvars_init));
