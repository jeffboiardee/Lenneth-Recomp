#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateItemList @ 0x4322f4

/* CMenuDLCProp_updateItemList() */

void __thiscall CMenuDLCProp_updateItemList(CMenuDLCProp *self)

{
  undefined *puVar1;
  ulong uVar2;
  long lVar3;
  long lVar4;
  
  ScrollModule_forceScrollTop(*(ScrollModule **)(((unsigned char *)self) + 0xd8));
  ScrollModule_resetScrollVal(*(ScrollModule **)(((unsigned char *)self) + 0xd8));
  ScrollModule_resetButtonList(*(ScrollModule **)(((unsigned char *)self) + 0xd8));
  puVar1 = (decltype(puVar1))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
  if ((*(int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x54) == 1) &&
     ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x70)) != 0)) {
    uVar2 = 1;
    *(undefined8 *)(((unsigned char *)self) + 0x1a0) = 0xffffffff00000000;
  }
  else {
    uVar2 = 0;
  }
  if ((*(int *)(puVar1 + 0xec) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x108)) != 0))
  {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc00, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x184) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x1a0)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc08, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x21c) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x238)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc10, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x2b4) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x2d0)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc18, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x34c) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x368)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc20, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x3e4) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x400)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc28, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x47c) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x498)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc30, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x514) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x530)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc38, 0, 8);
  }
  if ((*(int *)(puVar1 + 0x5ac) == 1) && ((*(uint *)(((unsigned char *)self) + 0xc0) & *(uint *)(puVar1 + 0x5c8)) != 0)
     ) {
    lVar3 = uVar2 * 4;
    uVar2 = (ulong)((int)uVar2 + 1);
    *(undefined8 *)(((unsigned char *)self) + lVar3 + 0x1a0) = lift_load(&DAT_009ddc40, 0, 8);
  }
  lVar3 = 0;
  if (uVar2 == 0) goto LAB_00432554;
  do {
    CDLCPropBoard_AdjustItemInfo(*(CDLCPropBoard **)(((unsigned char *)self) + lVar3 * 8 + 0x150),
               (StDLCInfo *)(puVar1 + (long)*(int *)(((unsigned char *)self) + lVar3 * 4 + 0x1a0) * 0x98),
               *(void **)(((unsigned char *)self) + 0xd8));
    while( true ) {
      lVar3 = lVar3 + 1;
      if (lVar3 == 10) {
        if (((*(int *)(((unsigned char *)self) + 0x1e8) == 0) ||
            (CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x88),false,false),
            *(int *)(((unsigned char *)self) + 0x1e8) != 1)) &&
           (CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x90),false,false),
           *(int *)(((unsigned char *)self) + 0x1e8) == 2)) {
          lVar3 = 5;
        }
        else {
          CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + 0x98),false,false);
          lVar3 = (long)(*(int *)(((unsigned char *)self) + 0x1e8) + 3);
        }
        CSprSSBP_StInfoSSAE_SetKeyLock(*(StInfoSSAE **)(((unsigned char *)self) + lVar3 * 8 + 0x70),true,false);
        ScrollModule_addScrollMaxVal(*(ScrollModule **)(((unsigned char *)self) + 0xd8),0x10);
        return;
      }
      if (lVar3 < (long)uVar2) break;
LAB_00432554:
      lVar4 = *(long *)(((unsigned char *)self) + lVar3 * 8 + 0x150);
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(lVar4 + 0x70),false);
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(lVar4 + 0x78),false);
      CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(lVar4 + 0x80),false);
    }
  } while( true );
}


static lift_fn_register lift_reg_CMenuDLCProp_updateItemList(0x3322f4UL, (void *)static_cast<void (*)(CMenuDLCProp *)>(&CMenuDLCProp_updateItemList));
