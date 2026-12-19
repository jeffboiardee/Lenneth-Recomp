#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setIsPushSkipButton @ 0x422044

/* CVPDataBase_setIsPushSkipButton(bool) */

void __thiscall CVPDataBase_setIsPushSkipButton(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0x9d9] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setIsPushSkipButton(0x322044UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setIsPushSkipButton));
