#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsEndTitleEndFlag @ 0x4230e0

/* CVPDataBase_setIsEndTitleEndFlag(bool) */

void __thiscall CVPDataBase_setIsEndTitleEndFlag(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa40] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsEndTitleEndFlag(0x3230e0UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsEndTitleEndFlag));
