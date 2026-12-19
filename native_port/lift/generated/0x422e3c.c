#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setShowCampDotChara @ 0x422e3c

/* CVPDataBase_setShowCampDotChara(bool) */

void __thiscall CVPDataBase_setShowCampDotChara(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa38] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setShowCampDotChara(0x322e3cUL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setShowCampDotChara));
