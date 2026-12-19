#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6113d8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlFirst_initvars_init() */

extern "C" void BtlFirst_initvars_init(void)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_tmpRole_00bc3748, 0, 8);
  DAT_00d52530 = 0xffffffff;
  *(undefined2 *)lift_load(&PTR_tmpWepNo_00bc4288, 0, 8) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_tmpCounter_00bc25e0, 0, 8);
  puVar2[2] = 0;
  *(undefined2 *)puVar2 = 0;
  *puVar1 = 0;
  DAT_00d524d8 = 0;
  DAT_00d52388 = 0;
  DAT_00d5238c = 0;
  DAT_00d52514 = 0;
  DAT_00d52518 = 0;
  DAT_00d524f0 = 0;
  DAT_00d52390 = 0;
  DAT_00c0fbd0 = 0x400;
  DAT_00c0fbd4 = 0x1000;
  DAT_00c0fbd6 = 0x1020101;
  DAT_00d52528 = 0;
  DAT_00d52534 = 0;
  DAT_00d52538 = 0;
  DAT_00d52520 = 0;
  DAT_00d5251c = 0;
  DAT_00c0fbda = 0;
  uRam0000000000c0fbc8 = (decltype(uRam0000000000c0fbc8))lift_load(&_UNK_00a12da8, 0, 8);
  _DAT_00c0fbc0 = (decltype(_DAT_00c0fbc0))lift_load(&_DAT_00a12da0, 0, 8);
  DAT_00d52524 = 0;
  return;
}


static lift_fn_register lift_reg_BtlFirst_initvars_init(0x5113d8UL, (void *)static_cast<void (*)()>(&BtlFirst_initvars_init));
