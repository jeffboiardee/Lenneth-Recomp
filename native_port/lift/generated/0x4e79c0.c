#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeTexCache @ 0x4e79c0

/* XpTexClutMgr_Impl_removeTexCache(unsigned int, void const*) */

void __thiscall
XpTexClutMgr_Impl_removeTexCache(XpTexClutMgr_Impl *self,uint param_1,void *param_2)

{
  undefined *puVar1;
  bool bVar2;
  ulong uVar3;
  XpTexClutMgr_Impl *pXVar4;
  XpTexClutMgr_Impl *pXVar5;
  XpTexClutMgr_Impl *pXVar6;
  long lVar7;
  undefined8 *puVar8;
  long *plVar9;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance__00bc2508, 0, 8);
  uVar3 = 0;
  pXVar4 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + (ulong)(param_1 & 0x1f) * 0x10 + 0xf4820));
  while( true ) {
    if ((unsigned char *)pXVar4 == ((unsigned char *)self) + (ulong)(param_1 & 0x1f) * 0x10 + 0xf4818) {
      return;
    }
    pXVar5 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar4) + 8));
    if (*(void **)(((unsigned char *)pXVar4) + 0x48) == param_2) {
      pXVar6 = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar4) + 0x10);
      lVar7 = *(long *)pXVar6;
      plVar9 = (long *)(*(long **)(((unsigned char *)pXVar4) + 0x18));
      *(long **)(lVar7 + 8) = plVar9;
      *plVar9 = lVar7;
      *(XpTexClutMgr_Impl **)pXVar6 = pXVar6;
      lVar7 = *(long *)pXVar4;
      plVar9 = (long *)(*(long **)(((unsigned char *)pXVar4) + 8));
      *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar4) + 0x18) = pXVar6;
      *(long **)(lVar7 + 8) = plVar9;
      *plVar9 = lVar7;
      *(XpTexClutMgr_Impl **)pXVar4 = pXVar4;
      *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar4) + 8) = pXVar4;
      *(undefined4 *)(((unsigned char *)pXVar4) + 0x28) = 0;
      *(long *)(((unsigned char *)pXVar4) + 0x20) = 0;
      lVar7 = *(long *)puVar1;
      puVar8 = (undefined8 *)(*(undefined8 **)(lVar7 + 0xf4c20));
      *(undefined8 **)(((unsigned char *)pXVar4) + 8) = puVar8;
      *puVar8 = (undefined8)(pXVar4);
      *(long *)pXVar4 = lVar7 + 0xf4c18;
      *(XpTexClutMgr_Impl **)(lVar7 + 0xf4c20) = pXVar4;
    }
    if (0x270 < uVar3 >> 3) break;
    bVar2 = pXVar4 == pXVar5;
    uVar3 = uVar3 + 1;
    pXVar4 = (XpTexClutMgr_Impl *)(pXVar5);
    if (bVar2) {
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_removeTexCache(0x3e79c0UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *, uint, void *)>(&XpTexClutMgr_Impl_removeTexCache));
