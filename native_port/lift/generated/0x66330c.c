#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x66330c

/* eimy_initvars_init() */

extern "C" void eimy_initvars_init(void)

{
  undefined *puVar1;
  
  *(undefined2 *)lift_load(&PTR_cg_sleep_00bc5fa8, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_cg_ball_00bc1f08, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_cgkido_00bc2710, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_cgr_00bc06b0, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_eim_cnt_00bc42f8, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_eimy_mem_00bc3cb0, 0, 8);
  *(undefined8 *)((*(unsigned char **)&PTR_eimy_mem_00bc3cb0) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined8 *)(puVar1 + 0x18) = 0;
  *(undefined8 *)(puVar1 + 0x10) = 0;
  *(undefined8 *)(puVar1 + 0x28) = 0;
  *(undefined8 *)(puVar1 + 0x20) = 0;
  *(undefined8 *)(puVar1 + 0x38) = 0;
  *(undefined8 *)(puVar1 + 0x30) = 0;
  *(undefined8 *)(puVar1 + 0x48) = 0;
  *(undefined8 *)(puVar1 + 0x40) = 0;
  *(undefined8 *)(puVar1 + 0x58) = 0;
  *(undefined8 *)(puVar1 + 0x50) = 0;
  *(undefined4 *)lift_load(&PTR_orx_00bc4268, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_ory_00bc3770, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_dr_ang_00bbff90, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_drmove_00bc4c60, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_drvx_00bc0870, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_drvy_00bc5f08, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_eimy_kenatu_sw_00bc3c90, 0, 8) = 0;
  *(undefined8 *)lift_load(&PTR_emy_zan_00bc1648, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_bm_sleep_00bc3580, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_bm_ct_00bc0a98, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_bm_ph_00bc5dc8, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_fbm_00bc4970, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_bm_mv_00bc5ba8, 0, 8) = 0;
  *(undefined2 *)lift_load(&PTR_bm_ball_00bc54e8, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_eimy_initvars_init(0x56330cUL, (void *)static_cast<void (*)()>(&eimy_initvars_init));
