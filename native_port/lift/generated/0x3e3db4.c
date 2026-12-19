#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CreateGroup @ 0x3e3db4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CSSBPManager_CreateGroup() */

long __thiscall CSSBPManager_CreateGroup(CSSBPManager *self)

{
  undefined8 uVar1;
  undefined8 uVar2;
  long lVar3;
  CSSBPManager *pCVar4;
  
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009c7348, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009c7340, 0, 8);
  lVar3 = 0;
  pCVar4 = (CSSBPManager *)(((unsigned char *)self) + 0x71);
  do {
    if (((unsigned char *)pCVar4)[-1] == (unsigned char)0x0) {
      *(undefined2 *)(((unsigned char *)pCVar4) + -1) = 1;
      *(undefined8 *)(((unsigned char *)pCVar4) + -9) = uVar2;
      *(undefined8 *)(((unsigned char *)pCVar4) + -0x11) = uVar1;
      return lVar3;
    }
    lVar3 = lVar3 + 1;
    pCVar4 = (CSSBPManager *)(((unsigned char *)pCVar4) + 0x14);
  } while (lVar3 != 0x20);
  return 0;
}


static lift_fn_register lift_reg_CSSBPManager_CreateGroup(0x2e3db4UL, (void *)static_cast<long (*)(CSSBPManager *)>(&CSSBPManager_CreateGroup));
