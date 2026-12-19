#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reset @ 0x4e788c

/* XpTexClutMgr_Impl_reset() */

void __thiscall XpTexClutMgr_Impl_reset(XpTexClutMgr_Impl *self)

{
  bool bVar1;
  XpTexClutMgr_Impl *pXVar2;
  ulong uVar3;
  XpTexClutMgr_Impl *pXVar4;
  XpTexClutMgr_Impl *pXVar5;
  
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x68), self);
  uVar3 = 0;
  pXVar4 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + 0xf4c20));
  while( true ) {
    if ((unsigned char *)pXVar4 == ((unsigned char *)self) + 0xf4c18) {
      return;
    }
    pXVar2 = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar4) + 0x2c);
    pXVar5 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar4) + 8));
    if (*(int *)pXVar2 != 0) {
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


static lift_fn_register lift_reg_XpTexClutMgr_Impl_reset(0x3e788cUL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_reset));
