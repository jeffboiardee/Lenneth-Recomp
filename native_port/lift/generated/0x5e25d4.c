#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5e25d4

/* WldMap_WMInit_initvars_init() */

extern "C" void WldMap_WMInit_initvars_init(void)

{
  DAT_00c09660 = (decltype(lift_load_arg(&DAT_00c09660)))lift_load(&DAT_00a118d8, 0, 8);
  return;
}


static lift_fn_register lift_reg_WldMap_WMInit_initvars_init(0x4e25d4UL, (void *)static_cast<void (*)()>(&WldMap_WMInit_initvars_init));
