#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5f7810

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlLose_initvars_init() */

extern "C" void BtlLose_initvars_init(void)

{
  undefined *puVar1;
  GameOverPicture *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc56d0, 0, 8);
  uRam0000000000d52110 = 0;
  _DAT_00d52108 = 0;
  uRam0000000000d52120 = 0;
  _DAT_00d52118 = 0;
  uRam0000000000d52130 = 0;
  _DAT_00d52128 = 0;
  uRam0000000000d52140 = 0;
  _DAT_00d52138 = 0;
  DAT_00d52104 = 0;
  DAT_00d52101 = 0;
  DAT_00d52100 = 0;
  uRam0000000000d52160 = 0;
  _DAT_00d52158 = 0;
  uRam0000000000d52170 = 0;
  _DAT_00d52168 = 0;
  uRam0000000000d52180 = 0;
  _DAT_00d52178 = 0;
  uRam0000000000d52190 = 0;
  _DAT_00d52188 = 0;
  DAT_00d52198 = 0;
  self = (GameOverPicture *)(*(GameOverPicture **)lift_load(&PTR_s_instance_00bc56d0, 0, 8));
  DAT_00d520f8 = 0;
  DAT_00d520fc = 0;
  DAT_00d520f0 = 0;
  if (self != (GameOverPicture *)0x0) {
    Battle_GameOverPicture_dtor(self);
    lift_delete(self);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_BtlLose_initvars_init(0x4f7810UL, (void *)static_cast<void (*)()>(&BtlLose_initvars_init));
