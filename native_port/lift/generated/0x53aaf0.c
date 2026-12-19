#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x53aaf0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Field_FldMain_initvars_init() */

extern "C" void Field_FldMain_initvars_init(void)

{
  XpPicture *pXVar1;
  
  pXVar1 = (decltype(pXVar1))lift_load(&DAT_00d48d78, 0, 8);
  *(uint64_t *)&_DAT_00d48d70 = (uint64_t)(0);
  if ((XpPicture *)lift_load(&DAT_00d48d78, 0, 8) != (XpPicture *)0x0) {
    XpPicture_dtor(lift_load_arg(&DAT_00d48d78));
    lift_delete(pXVar1);
  }
  *(uint64_t *)&DAT_00d48d78 = (uint64_t)((XpPicture *)0x0);
  *(uint32_t *)&DAT_00d48d80 = (uint32_t)(0);
  DAT_00d48d84 = 0;
  return;
}


static lift_fn_register lift_reg_Field_FldMain_initvars_init(0x43aaf0UL, (void *)static_cast<void (*)()>(&Field_FldMain_initvars_init));
