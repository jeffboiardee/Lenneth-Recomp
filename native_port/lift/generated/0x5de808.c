#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5de808

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WldMap_WMMap_initvars_init() */

extern "C" void WldMap_WMMap_initvars_init(void)

{
  uRam0000000000c09658 = (decltype(uRam0000000000c09658))lift_load(&_UNK_00a11878, 0, 8);
  _DAT_00c09650 = (decltype(_DAT_00c09650))lift_load(&_DAT_00a11870, 0, 8);
  return;
}


static lift_fn_register lift_reg_WldMap_WMMap_initvars_init(0x4de808UL, (void *)static_cast<void (*)()>(&WldMap_WMMap_initvars_init));
