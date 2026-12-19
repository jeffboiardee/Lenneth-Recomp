#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// eraseUnuseTex @ 0x4e7928

/* XpTexClutMgr_Impl_eraseUnuseTex(unsigned long) */

void __thiscall XpTexClutMgr_Impl_eraseUnuseTex(XpTexClutMgr_Impl *self,ulong param_1)

{
  bool bVar1;
  XpTexClutMgr_Impl *pXVar2;
  ulong uVar3;
  XpTexClutMgr_Impl *pXVar4;
  XpTexClutMgr_Impl *pXVar5;
  
  uVar3 = 0;
  pXVar4 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + 0xf4c20));
  while( true ) {
    if ((unsigned char *)pXVar4 == ((unsigned char *)self) + 0xf4c18) {
      return;
    }
    pXVar5 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar4) + 8));
    if ((param_1 <= uVar3) && (pXVar2 = ((unsigned char *)pXVar4) + 0x2c, *(int *)pXVar2 != 0)) {
      glDeleteTextures(1,pXVar2);
      glGetError();
      *(int *)pXVar2 = 0;
    }
    if (0x270 < uVar3 >> 3) break;
    bVar1 = pXVar4 == pXVar5;
    uVar3 = uVar3 + 1;
    pXVar4 = (XpTexClutMgr_Impl *)(pXVar5);
    if (bVar1) {
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_eraseUnuseTex(0x3e7928UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *, ulong)>(&XpTexClutMgr_Impl_eraseUnuseTex));
