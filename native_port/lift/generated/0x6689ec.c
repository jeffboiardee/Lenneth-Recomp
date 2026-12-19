#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6689ec

/* Glay_initvars_init() */

extern "C" void Glay_initvars_init(void)

{
  undefined *puVar1;
  
  *(undefined4 *)lift_load(&PTR_gly_seid_00bc4f48, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_ice_00bc2360, 0, 8);
  *(undefined8 *)((*(unsigned char **)&PTR_ice_00bc2360) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined8 *)(puVar1 + 0x18) = 0;
  *(undefined8 *)(puVar1 + 0x10) = 0;
  *(undefined4 *)lift_load(&PTR_ice_phase_00bc3880, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_ice_ct_00bc12e8, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_ice_a_00bc5040, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_ice_x_00bc2a40, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_ice_sleep_00bc4670, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_icesm_00bc0590, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_glay_atkobj_00bc3d00, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_Glay_initvars_init(0x5689ecUL, (void *)static_cast<void (*)()>(&Glay_initvars_init));
