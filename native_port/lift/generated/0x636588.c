#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x636588

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* BtlSkill_initvars_init() */

extern "C" void BtlSkill_initvars_init(void)

{
  DAT_00d52668 = 0;
  DAT_00d52670 = 0;
  DAT_00d52680 = 0;
  DAT_00d52678 = 0;
  _DAT_00d52690 = 0;
  DAT_00d52688 = 0;
  _DAT_00d526a0 = 0;
  _DAT_00d52698 = 0;
  DAT_00d526a8 = 0;
  DAT_00d526b0 = 0;
  DAT_00d526b8 = 0;
  DAT_00d526c0 = 0;
  lift_load(&DAT_00d526c8, 0, 6) = 0;
  lift_load(&DAT_00d526c8, 6, 2) = 0;
  _DAT_00d526d0 = 0;
  lift_load(&DAT_00d526d6, 0, 6) = 0;
  lift_load(&DAT_00d526d6, 6, 2) = 0;
  uRam0000000000d526de = 0;
  lift_load(&DAT_00d526e8, 0, 6) = 0;
  lift_load(&DAT_00d526e8, 6, 2) = 0;
  _DAT_00d526f0 = 0;
  _DAT_00d52700 = 0;
  lift_load(&DAT_00d526f8, 0, 6) = 0;
  lift_load(&DAT_00d526f8, 6, 2) = 0;
  return;
}


static lift_fn_register lift_reg_BtlSkill_initvars_init(0x536588UL, (void *)static_cast<void (*)()>(&BtlSkill_initvars_init));
