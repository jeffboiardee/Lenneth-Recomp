#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitializeGroup @ 0x3e3e20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CSSBPManager_InitializeGroup() */

undefined8 __thiscall CSSBPManager_InitializeGroup(CSSBPManager *self)

{
  long lVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  uVar3 = (decltype(uVar3))lift_load(&_UNK_009c7348, 0, 8);
  uVar2 = (decltype(uVar2))lift_load(&_DAT_009c7340, 0, 8);
  lVar4 = 0;
  do {
    lVar1 = lVar4 + 0x14;
    *(undefined8 *)(((unsigned char *)self) + lVar4 + 0x7c) = uVar3;
    *(undefined8 *)(((unsigned char *)self) + lVar4 + 0x74) = uVar2;
    *(undefined2 *)(((unsigned char *)self) + lVar4 + 0x84) = 0;
    lVar4 = lVar1;
  } while (lVar1 != 0x26c);
  return 1;
}


static lift_fn_register lift_reg_CSSBPManager_InitializeGroup(0x2e3e20UL, (void *)static_cast<undefined8 (*)(CSSBPManager *)>(&CSSBPManager_InitializeGroup));
