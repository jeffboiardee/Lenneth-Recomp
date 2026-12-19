#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5cd95c

/* WldMap_WMNavi_initvars_init() */

extern "C" void WldMap_WMNavi_initvars_init(void)

{
  *(uint32_t *)&DAT_00c095d8 = (uint32_t)(0x610030);
  return;
}


static lift_fn_register lift_reg_WldMap_WMNavi_initvars_init(0x4cd95cUL, (void *)static_cast<void (*)()>(&WldMap_WMNavi_initvars_init));
