#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x580894

/* Field_SKorWtr_initvars_init() */

extern "C" void Field_SKorWtr_initvars_init(void)

{
  XpPicture *pXVar1;
  
  pXVar1 = (decltype(pXVar1))lift_load(&DAT_00d491a0, 0, 8);
  if ((XpPicture *)lift_load(&DAT_00d491a0, 0, 8) != (XpPicture *)0x0) {
    XpPicture_dtor(lift_load_arg(&DAT_00d491a0));
    lift_delete(pXVar1);
  }
  pXVar1 = (decltype(pXVar1))lift_load(&DAT_00d491a8, 0, 8);
  *(uint64_t *)&DAT_00d491a0 = (uint64_t)((XpPicture *)0x0);
  if ((XpPicture *)lift_load(&DAT_00d491a8, 0, 8) != (XpPicture *)0x0) {
    XpPicture_dtor(lift_load_arg(&DAT_00d491a8));
    lift_delete(pXVar1);
  }
  *(uint64_t *)&DAT_00d491a8 = (uint64_t)((XpPicture *)0x0);
  return;
}


static lift_fn_register lift_reg_Field_SKorWtr_initvars_init(0x480894UL, (void *)static_cast<void (*)()>(&Field_SKorWtr_initvars_init));
