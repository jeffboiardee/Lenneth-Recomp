#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x54ca00

/* Field_SOmkD1Sp_initvars_init() */

extern "C" void Field_SOmkD1Sp_initvars_init(void)

{
  XpPicture *pXVar1;
  
  pXVar1 = (decltype(pXVar1))lift_load(&DAT_00d48f08, 0, 8);
  if ((XpPicture *)lift_load(&DAT_00d48f08, 0, 8) != (XpPicture *)0x0) {
    XpPicture_dtor(lift_load_arg(&DAT_00d48f08));
    lift_delete(pXVar1);
  }
  *(uint64_t *)&DAT_00d48f08 = (uint64_t)((XpPicture *)0x0);
  return;
}


static lift_fn_register lift_reg_Field_SOmkD1Sp_initvars_init(0x44ca00UL, (void *)static_cast<void (*)()>(&Field_SOmkD1Sp_initvars_init));
