#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// texUsedSize @ 0x4e9d4c

/* XpTexClutMgr_Impl_texUsedSize() */

int __thiscall XpTexClutMgr_Impl_texUsedSize(XpTexClutMgr_Impl *self)

{
  int iVar1;
  long lVar2;
  XpTexClutMgr_Impl *pXVar3;
  
  lVar2 = 0;
  iVar1 = 0x1389;
  pXVar3 = (XpTexClutMgr_Impl *)(((unsigned char *)self) + 0xf4c18);
  do {
    pXVar3 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar3) + 8));
    if ((unsigned char *)pXVar3 == ((unsigned char *)self) + 0xf4c18) {
      iVar1 = (int)lVar2 + 1;
      break;
    }
    lVar2 = lVar2 + 1;
  } while (lVar2 != 5000);
  return 0x801 - iVar1;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_texUsedSize(0x3e9d4cUL, (void *)static_cast<int (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_texUsedSize));
