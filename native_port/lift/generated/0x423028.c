#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsSaveDataExist @ 0x423028

/* CVPDataBase_IsSaveDataExist() const */

bool __thiscall CVPDataBase_IsSaveDataExist(CVPDataBase *self)

{
  return (char)((char)((unsigned char *)self)[0x9c9] + (char)((unsigned char *)self)[0x9c8] + (char)((unsigned char *)self)[0x9ca]) != -(char)((unsigned char *)self)[0x9cb];
}


static lift_fn_register lift_reg_CVPDataBase_IsSaveDataExist(0x323028UL, (void *)static_cast<bool (*)(CVPDataBase *)>(&CVPDataBase_IsSaveDataExist));
