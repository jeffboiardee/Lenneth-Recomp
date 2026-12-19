#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6463e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlMain_initvars_init() */

extern "C" void BtlMain_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_fMovieRev_00bc3f98, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_fDrawEnd_00bc01a8, 0, 8);
  *(undefined8 *)lift_load(&PTR_bmem_00bc3850, 0, 8) = 0;
  *(undefined4 *)puVar2 = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_reserv_menu_overlay_00bc0670, 0, 8);
  *(undefined4 *)puVar1 = 0;
  DAT_00d52780 = 0;
  *puVar2 = 0;
  puVar3 = (decltype(puVar3))lift_load(&PTR_f3TurnOver_00bc3f48, 0, 8);
  puVar1 = (decltype(puVar1))lift_load(&PTR_fray_dush_st_00bc3d40, 0, 8);
  DAT_00d52754 = 0;
  DAT_00d52750 = 0;
  *(undefined4 *)lift_load(&PTR_debmes_00bc3b68, 0, 8) = 0;
  puVar4 = (decltype(puVar4))lift_load(&PTR_tmpWepNo_00bc4288, 0, 8);
  *puVar1 = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_tmpRole_00bc3748, 0, 8);
  *(undefined2 *)puVar3 = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_tmpCounter_00bc25e0, 0, 8);
  *(undefined2 *)puVar4 = 0;
  puVar3 = (decltype(puVar3))lift_load(&PTR_BattleFlag_00bc5398, 0, 8);
  puVar2[2] = 0;
  *(undefined2 *)puVar2 = 0;
  *puVar1 = 0;
  DAT_00d52768 = 0;
  DAT_00d52874 = 0;
  *(undefined2 *)puVar3 = 0;
  DAT_00d5287c = 0;
  DAT_00d52878 = 0;
  DAT_00d52870 = 0;
  DAT_00d52810 = 0;
  DAT_00d527f0 = 0;
  DAT_00d52808 = 0;
  DAT_00d52814 = 0;
  _DAT_00d527d0 = 0;
  _DAT_00d527d8 = 0;
  _DAT_00d527e0 = 0;
  _DAT_00d527e8 = 0;
  DAT_00d52818 = 0;
  DAT_00d527f4 = 0;
  DAT_00d527f8 = 0;
  free(lift_load_arg(&DAT_00d52820));
  DAT_00d52760 = 0;
  DAT_00d52830 = 0;
  DAT_00d52828 = 0;
  DAT_00d52840 = 0;
  DAT_00d52838 = 0;
  DAT_00d52850 = 0;
  DAT_00d52848 = 0;
  DAT_00d52860 = 0;
  DAT_00d52858 = 0;
  DAT_00d52868 = 0;
  _DAT_00d5278c = 0;
  _DAT_00d52784 = 0;
  _DAT_00d5279c = 0;
  _DAT_00d52794 = 0;
  uRam0000000000d527ac = 0;
  _DAT_00d527a4 = 0;
  uRam0000000000d527bc = 0;
  _DAT_00d527b4 = 0;
  *(uint64_t *)&DAT_00d52820 = (uint64_t)((void *)0x0);
  DAT_00d527c4 = 0;
  return;
}


static lift_fn_register lift_reg_BtlMain_initvars_init(0x5463e0UL, (void *)static_cast<void (*)()>(&BtlMain_initvars_init));
