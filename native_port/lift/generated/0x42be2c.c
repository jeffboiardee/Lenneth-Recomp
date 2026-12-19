#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// BuyDLCItem @ 0x42be2c

/* WARNING: Removing unreachable block (ram,0x0042be80) */
/* BuyDLCItem(int) */

undefined8 BuyDLCItem(int param_1)

{
  int iVar1;
  undefined *puVar2;
  CDLCItemRecover *pCVar3;
  ulong uVar4;
  StSaveData *self;
  undefined8 uVar5;
  long lVar6;
  CVPDataBase *pCVar7;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
  pCVar3 = (decltype(pCVar3))lift_load(&DAT_00c23fd0, 0, 8);
  if ((CDLCItemRecover *)lift_load(&DAT_00c23fd0, 0, 8) == (CDLCItemRecover *)0x0) {
    pCVar3 = (CDLCItemRecover *)(lift_new(0x38));
    *(undefined8 *)(((unsigned char *)pCVar3) + 0x18) = 0;
    *(undefined8 *)(((unsigned char *)pCVar3) + 0x20) = 0;
    *(undefined8 *)(((unsigned char *)pCVar3) + 0x10) = 0;
    (*(unsigned char *)pCVar3) = (unsigned char)0x1;
    *(undefined4 *)(((unsigned char *)pCVar3) + 4) = 0;
    *(undefined4 *)(((unsigned char *)pCVar3) + 8) = 0;
    ((unsigned char *)pCVar3)[0x10] = (unsigned char)0x0;
    iVar1 = *(int *)puVar2;
    *(undefined4 *)(((unsigned char *)pCVar3) + 0xc) = 0;
    *(undefined4 *)(((unsigned char *)pCVar3) + 0x30) = 0;
    *(undefined8 *)(((unsigned char *)pCVar3) + 0x28) = 0;
    *(uint64_t *)&DAT_00c23fd0 = (uint64_t)pCVar3;
    if (iVar1 == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2;
    }
    if (*(int *)(puVar2 + 0x98) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x98;
    }
    if (*(int *)(puVar2 + 0x130) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x130;
    }
    if (*(int *)(puVar2 + 0x1c8) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x1c8;
    }
    if (*(int *)(puVar2 + 0x260) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x260;
    }
    if (*(int *)(puVar2 + 0x2f8) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x2f8;
    }
    if (*(int *)(puVar2 + 0x390) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x390;
    }
    if (*(int *)(puVar2 + 0x428) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x428;
    }
    if (*(int *)(puVar2 + 0x4c0) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x4c0;
    }
    if (*(int *)(puVar2 + 0x558) == param_1) {
      *(undefined **)(((unsigned char *)pCVar3) + 0x28) = puVar2 + 0x558;
    }
  }
  CDLCItemRecover_ActionBuy(pCVar3);
  pCVar3 = (decltype(pCVar3))lift_load(&DAT_00c23fd0, 0, 8);
  if (*(int *)(lift_load(&DAT_00c23fd0, 0, 8) + 0x30) == -1) {
    if ((CDLCItemRecover *)lift_load(&DAT_00c23fd0, 0, 8) == (CDLCItemRecover *)0x0) {
      *(uint64_t *)&DAT_00c23fd0 = (uint64_t)((CDLCItemRecover *)0x0);
      return 0xffffffff;
    }
    if (((byte)((unsigned char *)lift_load(&DAT_00c23fd0, 0, 8))[0x10] & 1) != 0) {
      lift_delete(*(void **)(lift_load(&DAT_00c23fd0, 0, 8) + 0x20));
    }
    lift_delete(pCVar3);
    *(uint64_t *)&DAT_00c23fd0 = (uint64_t)((CDLCItemRecover *)0x0);
    return 0xffffffff;
  }
  if (*(int *)(lift_load(&DAT_00c23fd0, 0, 8) + 0x30) != 1) {
    return 0;
  }
  if (*(int *)puVar2 == param_1) {
    lVar6 = 0;
LAB_0042c06c:
    *(undefined4 *)(puVar2 + lVar6 * 0x98 + 0x50) = 1;
  }
  else {
    if (*(int *)(puVar2 + 0x98) == param_1) {
      lVar6 = 1;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x130) == param_1) {
      lVar6 = 2;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x1c8) == param_1) {
      lVar6 = 3;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x260) == param_1) {
      lVar6 = 4;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x2f8) == param_1) {
      lVar6 = 5;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x390) == param_1) {
      lVar6 = 6;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x428) == param_1) {
      lVar6 = 7;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x4c0) == param_1) {
      lVar6 = 8;
      goto LAB_0042c06c;
    }
    if (*(int *)(puVar2 + 0x558) == param_1) {
      lVar6 = 9;
      goto LAB_0042c06c;
    }
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  switch(param_1) {
  case 1:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c0bc to 0042c0bf has its CatchHandler @ 0042c500 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,1);
    if ((uVar4 & 1) != 0) {
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c0e8 to 0042c0eb has its CatchHandler @ 0042c4e4 */
        CVPDataBase_CVPDataBase(pCVar7);
        *(CVPDataBase **)puVar2 = pCVar7;
      }
      uVar5 = 1;
LAB_0042c348:
      CVPDataBase_SetCheatEnable(pCVar7,uVar5,1);
    }
    break;
  case 2:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c10c to 0042c10f has its CatchHandler @ 0042c4fc */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,2);
    if ((uVar4 & 1) != 0) {
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c138 to 0042c13b has its CatchHandler @ 0042c4e0 */
        CVPDataBase_CVPDataBase(pCVar7);
LAB_0042c298:
        *(CVPDataBase **)puVar2 = pCVar7;
      }
LAB_0042c29c:
      uVar5 = 2;
      goto LAB_0042c348;
    }
    break;
  case 3:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c154 to 0042c157 has its CatchHandler @ 0042c4f8 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,3);
    if ((uVar4 & 1) != 0) {
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c180 to 0042c183 has its CatchHandler @ 0042c4dc */
        CVPDataBase_CVPDataBase(pCVar7);
        *(CVPDataBase **)puVar2 = pCVar7;
      }
      uVar5 = 4;
      goto LAB_0042c348;
    }
    break;
  case 4:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c1a4 to 0042c1a7 has its CatchHandler @ 0042c4f4 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,4);
    if ((uVar4 & 1) != 0) {
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c1d0 to 0042c1d3 has its CatchHandler @ 0042c4d8 */
        CVPDataBase_CVPDataBase(pCVar7);
        *(CVPDataBase **)puVar2 = pCVar7;
      }
      uVar5 = 8;
      goto LAB_0042c348;
    }
    break;
  case 5:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c1f4 to 0042c1f7 has its CatchHandler @ 0042c4f0 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,5);
    if ((uVar4 & 1) != 0) {
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c220 to 0042c223 has its CatchHandler @ 0042c4d4 */
        CVPDataBase_CVPDataBase(pCVar7);
LAB_0042c340:
        *(CVPDataBase **)puVar2 = pCVar7;
      }
LAB_0042c344:
      uVar5 = 0x10;
      goto LAB_0042c348;
    }
    break;
  case 6:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c23c to 0042c23f has its CatchHandler @ 0042c4ec */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,6);
    if ((uVar4 & 1) != 0) {
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c268 to 0042c26b has its CatchHandler @ 0042c4d0 */
        CVPDataBase_CVPDataBase(pCVar7);
        *(CVPDataBase **)puVar2 = pCVar7;
      }
      CVPDataBase_SetCheatEnable(pCVar7,1,1);
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c294 to 0042c297 has its CatchHandler @ 0042c4cc */
        CVPDataBase_CVPDataBase(pCVar7);
        goto LAB_0042c298;
      }
      goto LAB_0042c29c;
    }
    break;
  case 7:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c2b8 to 0042c2bb has its CatchHandler @ 0042c4e8 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,7);
    if ((uVar4 & 1) != 0) {
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c2e4 to 0042c2e7 has its CatchHandler @ 0042c4c8 */
        CVPDataBase_CVPDataBase(pCVar7);
        *(CVPDataBase **)puVar2 = pCVar7;
      }
      CVPDataBase_SetCheatEnable(pCVar7,4,1);
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c310 to 0042c313 has its CatchHandler @ 0042c4c4 */
        CVPDataBase_CVPDataBase(pCVar7);
        *(CVPDataBase **)puVar2 = pCVar7;
      }
      CVPDataBase_SetCheatEnable(pCVar7,8,1);
      pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar7 == (CVPDataBase *)0x0) {
        pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c33c to 0042c33f has its CatchHandler @ 0042c4c0 */
        CVPDataBase_CVPDataBase(pCVar7);
        goto LAB_0042c340;
      }
      goto LAB_0042c344;
    }
  }
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c368 to 0042c36b has its CatchHandler @ 0042c51c */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,9);
  if ((uVar4 & 1) == 0) {
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c394 to 0042c397 has its CatchHandler @ 0042c508 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,8);
    if ((uVar4 & 1) != 0) goto LAB_0042c3ac;
  }
  else {
LAB_0042c3ac:
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c3c0 to 0042c3c3 has its CatchHandler @ 0042c510 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    CVPDataBase_SetCheatEnable(pCVar7,0x40,1);
  }
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c3ec to 0042c3ef has its CatchHandler @ 0042c518 */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
  uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,10);
  if ((uVar4 & 1) == 0) {
    pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
    if (pCVar7 == (CVPDataBase *)0x0) {
      pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c418 to 0042c41b has its CatchHandler @ 0042c504 */
      CVPDataBase_CVPDataBase(pCVar7);
      *(CVPDataBase **)puVar2 = pCVar7;
    }
    uVar4 = (decltype(uVar4))CVPDataBase_IsDLCBuy(pCVar7,8);
    if ((uVar4 & 1) == 0) goto LAB_0042c45c;
  }
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0042c444 to 0042c447 has its CatchHandler @ 0042c50c */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
  CVPDataBase_SetCheatEnable(pCVar7,0x80,1);
LAB_0042c45c:
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
  if (*(long *)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8) == 0) {
    self = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 0042c478 to 0042c47b has its CatchHandler @ 0042c514 */
    CVPSystemData_StSaveData_StSaveData(self);
    *(StSaveData **)puVar2 = self;
  }
  CVPSystemData_Save();
  pCVar3 = (decltype(pCVar3))lift_load(&DAT_00c23fd0, 0, 8);
  if ((CDLCItemRecover *)lift_load(&DAT_00c23fd0, 0, 8) != (CDLCItemRecover *)0x0) {
    if (((byte)((unsigned char *)lift_load(&DAT_00c23fd0, 0, 8))[0x10] & 1) != 0) {
      lift_delete(*(void **)(lift_load(&DAT_00c23fd0, 0, 8) + 0x20));
    }
    lift_delete(pCVar3);
  }
  *(uint64_t *)&DAT_00c23fd0 = (uint64_t)((CDLCItemRecover *)0x0);
  return 1;
}


static lift_fn_register lift_reg_BuyDLCItem(0x32be2cUL, (void *)static_cast<undefined8 (*)(int)>(&BuyDLCItem));
