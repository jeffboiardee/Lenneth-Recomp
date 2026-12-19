#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x55bf58

/* Field_FldMes_initvars_init() */

extern "C" void Field_FldMes_initvars_init(void)

{
  PageWaitButton *pPVar1;
  XpPicture *pXVar2;
  
  pXVar2 = (decltype(pXVar2))lift_load(&DAT_00d49080, 0, 8);
  if ((XpPicture *)lift_load(&DAT_00d49080, 0, 8) != (XpPicture *)0x0) {
    XpPicture_dtor(lift_load_arg(&DAT_00d49080));
    lift_delete(pXVar2);
  }
  pPVar1 = (decltype(pPVar1))lift_load(&DAT_00d49078, 0, 8);
  *(uint64_t *)&DAT_00d49080 = (uint64_t)((XpPicture *)0x0);
  if ((PageWaitButton *)lift_load(&DAT_00d49078, 0, 8) != (PageWaitButton *)0x0) {
    PageWaitButton_dtor(lift_load_arg(&DAT_00d49078));
    lift_delete(pPVar1);
  }
  *(uint64_t *)&DAT_00d49078 = (uint64_t)((PageWaitButton *)0x0);
  return;
}


static lift_fn_register lift_reg_Field_FldMes_initvars_init(0x45bf58UL, (void *)static_cast<void (*)()>(&Field_FldMes_initvars_init));
