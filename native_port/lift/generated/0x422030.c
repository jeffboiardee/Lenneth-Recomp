#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setOpeningSkipFlag @ 0x422030

/* CVPDataBase_setOpeningSkipFlag(bool) */

void __thiscall CVPDataBase_setOpeningSkipFlag(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0x9d1] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setOpeningSkipFlag(0x322030UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setOpeningSkipFlag));
