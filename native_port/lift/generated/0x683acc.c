#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x683acc

/* val_initvars_init() */

extern "C" void val_initvars_init(void)

{
  undefined *puVar1;
  
  *(undefined4 *)lift_load(&PTR_spear_00bc4750, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_spanm_00bc0458, 0, 8);
  *(undefined8 *)((*(unsigned char **)&PTR_spanm_00bc0458) + 8) = 0;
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
  *(undefined8 *)(puVar1 + 0x68) = 0;
  *(undefined8 *)(puVar1 + 0x60) = 0;
  *(undefined8 *)(puVar1 + 0x78) = 0;
  *(undefined8 *)(puVar1 + 0x70) = 0;
  *(undefined8 *)(puVar1 + 0x88) = 0;
  *(undefined8 *)(puVar1 + 0x80) = 0;
  *(undefined8 *)(puVar1 + 0x98) = 0;
  *(undefined8 *)(puVar1 + 0x90) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_spzananm_00bc5ec8, 0, 8);
  *(undefined8 *)((*(unsigned char **)&PTR_spzananm_00bc5ec8) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined8 *)(puVar1 + 0x18) = 0;
  *(undefined8 *)(puVar1 + 0x10) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_spx_00bc03d0, 0, 8);
  *(undefined8 *)lift_load(&PTR_spx_00bc03d0, 0, 8) = 0;
  *(undefined8 *)(puVar1 + 8) = 0;
  *(undefined4 *)(puVar1 + 0x10) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_spy_00bc5b60, 0, 8);
  *(undefined4 *)((*(unsigned char **)&PTR_spy_00bc5b60) + 0x10) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined8 *)(puVar1 + 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_spz_00bc4e18, 0, 8);
  *(undefined8 *)lift_load(&PTR_spz_00bc4e18, 0, 8) = 0;
  *(undefined8 *)(puVar1 + 8) = 0;
  *(undefined4 *)(puVar1 + 0x10) = 0;
  *(undefined4 *)lift_load(&PTR_spvx_00bc2dc8, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_spvy_00bc21a8, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_zan_update_00bc17e0, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_fSpearZan_00bc2588, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_spx2_00bc2630, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_spy2_00bc47e0, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_spz2_00bc0720, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_emove_00bc1f70, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_fsetemove_00bbfff8, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_ring1_00bc48f0, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_ring2_00bc5158, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_valwait_00bc5710, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_yari_fade_00bbffe8, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_yari_aura_00bc35f8, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_nvl_lvl_00bc3098, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_spear2_00bc1d68, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s2ofx_00bc1168, 0, 8);
  *(undefined4 *)((*(unsigned char **)&PTR_s2ofx_00bc1168) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s2ofy_00bc07c0, 0, 8);
  *(undefined4 *)((*(unsigned char **)&PTR_s2ofy_00bc07c0) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s2sleep_00bc1338, 0, 8);
  *(undefined4 *)((*(unsigned char **)&PTR_s2sleep_00bc1338) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s2ct_00bc2988, 0, 8);
  *(undefined4 *)((*(unsigned char **)&PTR_s2ct_00bc2988) + 8) = 0;
  *(undefined8 *)puVar1 = 0;
  *(undefined4 *)lift_load(&PTR_sp2fade_00bc5208, 0, 8) = 0;
  *(undefined4 *)lift_load(&PTR_hold_se_00bc5090, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_val_initvars_init(0x583accUL, (void *)static_cast<void (*)()>(&val_initvars_init));
