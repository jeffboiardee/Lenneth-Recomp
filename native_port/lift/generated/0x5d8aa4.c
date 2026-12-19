#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5d8aa4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WldMap_WMSub_initvars_init() */

extern "C" void WldMap_WMSub_initvars_init(void)

{
  _DAT_00d51f30 = 0;
  uRam0000000000c09628 = (decltype(uRam0000000000c09628))lift_load(&_UNK_00a11788, 0, 8);
  _DAT_00c09620 = (decltype(_DAT_00c09620))lift_load(&_DAT_00a11780, 0, 8);
  return;
}


static lift_fn_register lift_reg_WldMap_WMSub_initvars_init(0x4d8aa4UL, (void *)static_cast<void (*)()>(&WldMap_WMSub_initvars_init));
