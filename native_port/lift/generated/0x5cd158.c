#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5cd158

/* WldMap_WMData_initvars_init() */

extern "C" void WldMap_WMData_initvars_init(void)

{
  undefined *puVar1;
  SysGrpRes *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc0028, 0, 8);
  self = (SysGrpRes *)(*(SysGrpRes **)lift_load(&PTR_s_instance_00bc0028, 0, 8));
  if (self != (SysGrpRes *)0x0) {
    WldMap_SysGrpRes_dtor(self);
    lift_delete(self);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_WldMap_WMData_initvars_init(0x4cd158UL, (void *)static_cast<void (*)()>(&WldMap_WMData_initvars_init));
