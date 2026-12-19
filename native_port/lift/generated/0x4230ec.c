#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getIsEndTitleEndFlag @ 0x4230ec

/* CVPDataBase_getIsEndTitleEndFlag() const */

unsigned long __thiscall CVPDataBase_getIsEndTitleEndFlag(CVPDataBase *self)

{
  return ((unsigned char *)self)[0xa40];
}


static lift_fn_register lift_reg_CVPDataBase_getIsEndTitleEndFlag(0x3230ecUL, (void *)static_cast<unsigned long (*)(CVPDataBase *)>(&CVPDataBase_getIsEndTitleEndFlag));
