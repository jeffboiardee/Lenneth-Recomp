#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5da0f0

/* WldMap_WMDebug_initvars_init() */

extern "C" void WldMap_WMDebug_initvars_init(void)

{
  *(uint16_t *)&DAT_00c09630 = (uint16_t)(0x1a8);
  DAT_00d51f48 = 0;
  *(uint16_t *)&DAT_00c09634 = (uint16_t)(0x10);
  *(uint16_t *)&DAT_00d51f4c = (uint16_t)(0);
  return;
}


static lift_fn_register lift_reg_WldMap_WMDebug_initvars_init(0x4da0f0UL, (void *)static_cast<void (*)()>(&WldMap_WMDebug_initvars_init));
