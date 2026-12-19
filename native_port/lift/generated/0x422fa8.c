#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsCeraficGateSaveData @ 0x422fa8

/* CVPDataBase_IsCeraficGateSaveData(int) const */

bool __thiscall CVPDataBase_IsCeraficGateSaveData(CVPDataBase *self,int param_1)

{
  ushort uVar1;
  long lVar2;
  
  if ((3 < (uint)param_1) || (lVar2 = (long)param_1, ((unsigned char *)self)[lVar2 + 0x9c8] == (unsigned char)0x0)) {
    return false;
  }
  uVar1 = *(ushort *)(*(long *)(((unsigned char *)self) + 0x9b8) + lVar2 * 0xdc + 0xc);
  if ((uVar1 == 0x171) ||
     ((uVar1 == 0x3e9 && (*(char *)(*(long *)(((unsigned char *)self) + 0x9c0) + lVar2 * 0x2364 + 0x8f6) == '\x19'))))
  {
    return true;
  }
  return uVar1 - 0x3ef < 0x69;
}


static lift_fn_register lift_reg_CVPDataBase_IsCeraficGateSaveData(0x322fa8UL, (void *)static_cast<bool (*)(CVPDataBase *, int)>(&CVPDataBase_IsCeraficGateSaveData));
