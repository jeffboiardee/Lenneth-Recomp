#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCampValEquArrow @ 0x423148

/* CVPDataBase_setCampValEquArrow(bool) */

void __thiscall CVPDataBase_setCampValEquArrow(CVPDataBase *self,bool param_1)

{
  ((unsigned char *)self)[0x9d0] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setCampValEquArrow(0x323148UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setCampValEquArrow));
