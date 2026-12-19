#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsSeraficMode @ 0x42207c

/* CVPDataBase_setIsSeraficMode(bool) */

void __thiscall CVPDataBase_setIsSeraficMode(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0x9db] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsSeraficMode(0x32207cUL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsSeraficMode));
