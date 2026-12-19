#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x5a3434

/* FldMovieSubTitle_initvars_init() */

extern "C" void FldMovieSubTitle_initvars_init(void)

{
  undefined *puVar1;
  void *pvVar2;
  FLabel *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc5968, 0, 8);
  pvVar2 = *(void **)lift_load(&PTR_s_instance_00bc5968, 0, 8);
  if (pvVar2 != (void *)0x0) {
    self = (FLabel *)(*(FLabel **)((long)pvVar2 + 8));
    if (self != (FLabel *)0x0) {
      FLabel_dtor(self);
      lift_delete(self);
    }
    lift_delete(pvVar2);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_FldMovieSubTitle_initvars_init(0x4a3434UL, (void *)static_cast<void (*)()>(&FldMovieSubTitle_initvars_init));
