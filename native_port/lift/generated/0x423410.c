#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getIsCheckTitleSave @ 0x423410

/* CVPDataBase_getIsCheckTitleSave() const */

unsigned long __thiscall CVPDataBase_getIsCheckTitleSave(CVPDataBase *self)

{
  return ((unsigned char *)self)[0xa45];
}


static lift_fn_register lift_reg_CVPDataBase_getIsCheckTitleSave(0x323410UL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getIsCheckTitleSave));
