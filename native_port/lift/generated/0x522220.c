#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x522220

/* Camp_CTCFCard_initvars_init() */

extern "C" void Camp_CTCFCard_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_save_xp_flag0_00bc43f0, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_save_xp_src0_00bc38e0, 0, 8);
  *(undefined8 *)lift_load(&PTR_save_xp_dst0_00bc2f48, 0, 8) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined4 *)puVar2 = 0;
  return;
}


static lift_fn_register lift_reg_Camp_CTCFCard_initvars_init(0x422220UL, (void *)static_cast<void (*)()>(&Camp_CTCFCard_initvars_init));
