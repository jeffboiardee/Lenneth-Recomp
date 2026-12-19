#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5d5490

/* WldMap_WMMap2_initvars_init() */

extern "C" void WldMap_WMMap2_initvars_init(void)

{
  DAT_00c09610 = (decltype(lift_load_arg(&DAT_00c09610)))lift_load(&DAT_00a11738, 0, 8);
  return;
}


static lift_fn_register lift_reg_WldMap_WMMap2_initvars_init(0x4d5490UL, (void *)static_cast<void (*)()>(&WldMap_WMMap2_initvars_init));
