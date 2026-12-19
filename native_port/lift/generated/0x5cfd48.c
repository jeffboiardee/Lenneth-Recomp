#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5cfd48

/* WldMap_WMMsg_initvars_init() */

extern "C" void WldMap_WMMsg_initvars_init(void)

{
  return;
}


static lift_fn_register lift_reg_WldMap_WMMsg_initvars_init(0x4cfd48UL, (void *)static_cast<void (*)()>(&WldMap_WMMsg_initvars_init));
