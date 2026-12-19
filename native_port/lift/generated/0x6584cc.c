#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6584cc

/* arueze_initvars_init() */

extern "C" void arueze_initvars_init(void)

{
  undefined *puVar1;
  
  *(undefined4 *)lift_load(&PTR_fOnwait_00bc5198, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_fOffwait_00bc1b88, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_slowwait_00bc5728, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_arz_se_ph_00bc0c40, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_arz_se_time_00bc0d10, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_arz_se_act_00bc5ba0, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_arz_se_sleep_00bc3e70, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_arz_se_id_00bc46e8, 0, 8);
  *(undefined8 *)lift_load(&PTR_arz_se_id_00bc46e8, 0, 8) = 0;
  *(undefined8 *)(puVar1 + 8) = 0;
  *(undefined4 *)lift_load(&PTR_arz_zanzo_00bc1450, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_arueze_initvars_init(0x5584ccUL, (void *)static_cast<void (*)()>(&arueze_initvars_init));
