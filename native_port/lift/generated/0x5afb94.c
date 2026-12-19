#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5afb94

/* GodCamp_GCData_initvars_init() */

extern "C" void GodCamp_GCData_initvars_init(void)

{
  undefined *puVar1;
  void *pvVar2;
  XpPicture *self;
  long lVar3;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc0b78, 0, 8);
  pvVar2 = *(void **)lift_load(&PTR_s_instance_00bc0b78, 0, 8);
  if (pvVar2 != (void *)0x0) {
    self = (XpPicture *)((long)pvVar2 + 0x1b60);
    lVar3 = -0x1bc0;
    do {
      XpPicture_dtor(self);
      lVar3 = lVar3 + 0x60;
      self = (XpPicture *)(((unsigned char *)self) + -0x60);
    } while (lVar3 != 0);
    lift_delete(pvVar2);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_GodCamp_GCData_initvars_init(0x4afb94UL, (void *)static_cast<void (*)()>(&GodCamp_GCData_initvars_init));
