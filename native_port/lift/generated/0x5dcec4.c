#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5dcec4

/* WldMap_WMInfo_initvars_init() */

extern "C" void WldMap_WMInfo_initvars_init(void)

{
  DAT_00c09640 = 0xfcfffcff;
  DAT_00c09644 = 0xff;
  DAT_00c09638 = (decltype(lift_load_arg(&DAT_00c09638)))lift_load(&DAT_00a117c8, 0, 8);
  DAT_00c09648 = (decltype(lift_load_arg(&DAT_00c09648)))lift_load(&DAT_00a117d0, 0, 8);
  return;
}


static lift_fn_register lift_reg_WldMap_WMInfo_initvars_init(0x4dcec4UL, (void *)static_cast<void (*)()>(&WldMap_WMInfo_initvars_init));
