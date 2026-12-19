#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6ecfac

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Title_TitMain_initvars_init() */

extern "C" void Title_TitMain_initvars_init(void)

{
  uRam0000000000c13a88 = (decltype(uRam0000000000c13a88))lift_load(&_UNK_00a1ac04, 0, 8);
  _DAT_00c13a80 = (decltype(_DAT_00c13a80))lift_load(&_DAT_00a1abfc, 0, 8);
  uRam0000000000c13a98 = (decltype(uRam0000000000c13a98))lift_load(&_UNK_00a1ac14, 0, 8);
  _DAT_00c13a90 = (decltype(_DAT_00c13a90))lift_load(&_DAT_00a1ac0c, 0, 8);
  uRam0000000000c13aa8 = (decltype(uRam0000000000c13aa8))lift_load(&_UNK_00a1ac24, 0, 8);
  _DAT_00c13aa0 = (decltype(_DAT_00c13aa0))lift_load(&_DAT_00a1ac1c, 0, 8);
  uRam0000000000c13ab3 = (decltype(uRam0000000000c13ab3))lift_load(&_UNK_00a1ac2f, 0, 8);
  _DAT_00c13aab = (decltype(_DAT_00c13aab))lift_load(&_DAT_00a1ac27, 0, 8);
  uRam0000000000c13ab0 = (decltype(uRam0000000000c13ab0))lift_load(&_UNK_00a1ac2c, 0, 8);
  uRam0000000000c13a78 = (decltype(uRam0000000000c13a78))lift_load(&_UNK_00a1abf4, 0, 8);
  _DAT_00c13a70 = (decltype(_DAT_00c13a70))lift_load(&_DAT_00a1abec, 0, 8);
  return;
}


static lift_fn_register lift_reg_Title_TitMain_initvars_init(0x5ecfacUL, (void *)static_cast<void (*)()>(&Title_TitMain_initvars_init));
