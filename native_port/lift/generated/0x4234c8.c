#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSkipFieldFadeIn @ 0x4234c8

/* CVPDataBase_setSkipFieldFadeIn(bool) */

void __thiscall CVPDataBase_setSkipFieldFadeIn(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0xa59] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setSkipFieldFadeIn(0x3234c8UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setSkipFieldFadeIn));
