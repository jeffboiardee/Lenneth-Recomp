#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsGoSeraficFlag @ 0x422090

/* CVPDataBase_setIsGoSeraficFlag(bool) */

void __thiscall CVPDataBase_setIsGoSeraficFlag(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0x9da] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsGoSeraficFlag(0x322090UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsGoSeraficFlag));
