#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMapID @ 0x4231e8

/* CVPDataBase_getMapID(int) const */

long __thiscall CVPDataBase_getMapID(CVPDataBase *self,int param_1)

{
  long lVar1;
  
  lVar1 = 0;
  while ((param_1 < *(short *)((*(unsigned char **)&PTR_gMapNameList_00bc4e68) + lVar1) ||
         (*(short *)((*(unsigned char **)&PTR_gMapNameList_00bc4e68) + lVar1 + 2) < param_1))) {
    lVar1 = lVar1 + 0x10;
    if (lVar1 == 0x2a0) {
      return 0xffffffff;
    }
  }
  return (long)*(short *)((*(unsigned char **)&PTR_gMapNameList_00bc4e68) + lVar1 + 4);
}


static lift_fn_register lift_reg_CVPDataBase_getMapID(0x3231e8UL, (void *)static_cast<long (*)(CVPDataBase *, int)>(&CVPDataBase_getMapID));
