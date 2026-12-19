#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPrologFlag @ 0x4230cc

/* CVPDataBase_setPrologFlag(bool) */

void __thiscall CVPDataBase_setPrologFlag(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa3f] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setPrologFlag(0x3230ccUL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setPrologFlag));
