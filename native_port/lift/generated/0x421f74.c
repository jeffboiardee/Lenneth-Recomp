#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetSaveDataNum @ 0x421f74

/* CVPDataBase_GetSaveDataNum() const */

int __thiscall CVPDataBase_GetSaveDataNum(CVPDataBase *self)

{
  return (uint)((unsigned char *)self)[0x9c8] + (uint)((unsigned char *)self)[0x9c9] + (uint)((unsigned char *)self)[0x9ca] +
         (uint)((unsigned char *)self)[0x9cb];
}


static lift_fn_register lift_reg_CVPDataBase_GetSaveDataNum(0x321f74UL, (void *)static_cast<int (*)(CVPDataBase *)>(&CVPDataBase_GetSaveDataNum));
