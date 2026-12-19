#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// shopInit @ 0x432c30

/* CMenuDLCProp_shopInit() */

undefined8 __thiscall CMenuDLCProp_shopInit(CMenuDLCProp *self)

{
  int iVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  CommonDialog *pCVar7;
  ulong uVar8;
  char *pcVar9;
  CSSBPManager *pCVar10;
  StSaveData *pSVar11;
  CMenuDLCProp *pCVar12;
  long lVar13;
  long lVar14;
  
  pCVar12 = (CMenuDLCProp *)(((unsigned char *)self) + 200);
  *(undefined4 *)(((unsigned char *)self) + 0x200) = 0xffffffff;
  if (*(CommonDialog **)pCVar12 != (CommonDialog *)0x0) {
    uVar4 = (decltype(uVar4))CommonDialog_update(*(CommonDialog **)pCVar12);
    *(undefined4 *)(((unsigned char *)self) + 0x200) = uVar4;
    if (LIFT_DATA_PTR_BYTE(0xac5748) != '\0') {
      CommonDialog_close(*(CommonDialog **)pCVar12,10);
    }
  }
  iVar5 = *(int *)(((unsigned char *)self) + 0x1dc);
  if (iVar5 < 700) {
    if (iVar5 < 0x6e) {
      switch(iVar5) {
      case 0:
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x70) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x70) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x78) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x78) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x80) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x80) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x88) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x88) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x90) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x90) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x98) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x98) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa0) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0xa8) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa8) + 6) = 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0xb0) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xb0) + 6) = 0;
        }
        puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
        pCVar10 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
        if (pCVar10 == (CSSBPManager *)0x0) {
          pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00432d70 to 00432d73 has its CatchHandler @ 00433568 */
          CSSBPManager_CSSBPManager(pCVar10);
          *(CSSBPManager **)puVar2 = pCVar10;
        }
        ((unsigned char *)pCVar10)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
        *(undefined4 *)(((unsigned char *)self) + 500) = 0;
        *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 10;
        return 0;
      case 1:
      case 2:
      case 3:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 0xb:
      case 0xc:
      case 0xd:
      case 0xe:
      case 0xf:
      case 0x10:
      case 0x11:
      case 0x12:
      case 0x13:
        goto switchD_00432cc0_caseD_1;
      case 10:
        pCVar7 = (CommonDialog *)(*(CommonDialog **)pCVar12);
        if (pCVar7 != (CommonDialog *)0x0) {
          CommonDialog_dtor(pCVar7);
          lift_delete(pCVar7);
          *(undefined8 *)pCVar12 = 0;
        }
        pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00433134 to 00433167 has its CatchHandler @ 00433574 */
        CommonDialog_CommonDialog(pCVar7,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x10),640.0,360.0,600.0,400.0,14000
                   ,false,(CommonDialogTextDispBase *)0x0,0);
        pcVar9 = (char *)(*(char **)lift_load(&PTR_strDLCRecoveryWaitTbl_00bc5b78, 0, 8));
        *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar7;
        CommonDialog_createLittleLine1LoadButton(pCVar7,pcVar9);
        CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
        uVar4 = 0x14;
        break;
      case 0x14:
        uVar4 = 0x15;
        break;
      case 0x15:
        lVar13 = (decltype(lVar13))fine_lib_Lib_ConnectProt_getInstance();
        if ((*(byte *)(lVar13 + 8) & 1) == 0) {
          uVar8 = (decltype(uVar8))fine_lib_Lib_DeviceSystem_isNetworkConnect((char *)(lVar13 + 9));
          puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
        }
        else {
          uVar8 = (decltype(uVar8))fine_lib_Lib_DeviceSystem_isNetworkConnect(*(char **)(lVar13 + 0x18));
          puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
        }
        *(uint64_t *)&PTR_ShopTblDLC_00bc00f8 = (uint64_t)(puVar2);
        if ((uVar8 & 1) == 0) {
          uVar4 = 1000;
        }
        else {
          *(undefined4 *)(puVar2 + 0x54) = 1;
          *(undefined4 *)(puVar2 + 0xec) = 1;
          *(undefined4 *)(puVar2 + 0x184) = 1;
          *(undefined4 *)(puVar2 + 0x21c) = 1;
          *(undefined4 *)(puVar2 + 0x2b4) = 1;
          *(undefined4 *)(puVar2 + 0x34c) = 1;
          *(undefined4 *)(puVar2 + 0x3e4) = 1;
          *(undefined4 *)(puVar2 + 0x47c) = 1;
          *(undefined4 *)(puVar2 + 0x514) = 1;
          *(undefined4 *)(puVar2 + 0x5ac) = 1;
          uVar4 = 100;
        }
        break;
      default:
        if (iVar5 != 100) {
          return 0;
        }
        iVar5 = UpdatePriceList();
        if (iVar5 != -1) {
          if (iVar5 == 1) {
            CMenuDLCProp_updateItemList(self);
            *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 200;
            CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
            return 0;
          }
          return 0;
        }
        CMenuDLCProp_clearItemList(self);
        CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
        uVar4 = 0x6e;
      }
    }
    else if (iVar5 < 300) {
      if (iVar5 == 0x6e) goto LAB_00433288;
      if (iVar5 != 200) {
        return 0;
      }
      iVar5 = RecoveryDLCItem();
      if (1 < iVar5 + 2U) {
        if (iVar5 != 1) {
          return 0;
        }
        CMenuDLCProp_updateItemList(self);
        puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
        puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
        lVar13 = 0;
        do {
          iVar5 = (&DAT_009ddda4)[lVar13 * 2];
          lVar14 = 0;
          do {
            if (*(int *)(puVar2 + lVar14) == iVar5) {
              pSVar11 = (StSaveData *)(*(StSaveData **)puVar3);
              iVar1 = *(int *)(puVar2 + lVar14 + 0x50);
              if (pSVar11 == (StSaveData *)0x0) {
                pSVar11 = (StSaveData *)(lift_new(0x594));
                CVPSystemData_StSaveData_StSaveData(pSVar11);
                *(StSaveData **)puVar3 = pSVar11;
              }
              uVar6 = 1 << (ulong)((&DAT_009ddda0)[lVar13 * 2] & 0x1f);
              if (iVar1 == 0) {
                uVar6 = *(uint *)(((unsigned char *)pSVar11) + 0x1c) & (uVar6 ^ 0xffffffff);
              }
              else {
                uVar6 = *(uint *)(((unsigned char *)pSVar11) + 0x1c) | uVar6;
              }
              *(uint *)(((unsigned char *)pSVar11) + 0x1c) = uVar6;
            }
            lVar14 = lVar14 + 0x98;
          } while (lVar14 != 0x5f0);
          lVar13 = lVar13 + 1;
        } while (lVar13 != 10);
        if (*(long *)puVar3 == 0) {
          pSVar11 = (StSaveData *)(lift_new(0x594));
          CVPSystemData_StSaveData_StSaveData(pSVar11);
          *(StSaveData **)puVar3 = pSVar11;
        }
        CVPSystemData_Save();
        CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
        *(unsigned char *)((char *)((unsigned char *)self) + 0x1e4) = 0x1;
        *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 300;
        return 0;
      }
      CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
      uVar4 = 300;
    }
    else if (iVar5 == 300) {
      uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar12);
      if ((uVar8 & 1) == 0) {
        return 0;
      }
      pCVar7 = (CommonDialog *)(*(CommonDialog **)pCVar12);
      if (pCVar7 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar7);
        lift_delete(pCVar7);
      }
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
      if (((unsigned char *)self)[0x1e4] == (unsigned char)0x0) {
        uVar4 = 500;
      }
      else {
        uVar4 = 400;
      }
    }
    else if (iVar5 == 400) {
      uVar4 = 900;
    }
    else {
      if (iVar5 != 500) {
        return 0;
      }
      pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00432e40 to 00432e6f has its CatchHandler @ 00433578 */
      CommonDialog_CommonDialog(pCVar7,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      pcVar9 = (char *)(*(char **)lift_load(&PTR_strDLCRecoveryFailedTbl_00bc3e10, 0, 8));
      *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar7;
      CommonDialog_createLittleLine1OkButton(pCVar7,pcVar9,1);
      CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
      uVar4 = 700;
    }
  }
  else if (iVar5 < 0x3f2) {
    if (iVar5 < 1000) {
      if (iVar5 != 700) {
        if (iVar5 != 900) {
          return 0;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x70) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x70) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x78) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x78) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x80) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x80) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x88) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x88) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x90) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x90) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0x98) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x98) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0xa0) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa0) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0xa8) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xa8) + 6) = 1;
        }
        if (*(char *)(*(long *)(((unsigned char *)self) + 0xb0) + 5) != '\0') {
          *(undefined1 *)(*(long *)(((unsigned char *)self) + 0xb0) + 6) = 1;
        }
        puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
        pCVar10 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
        if (pCVar10 == (CSSBPManager *)0x0) {
          pCVar10 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00432f88 to 00432f8b has its CatchHandler @ 00433564 */
          CSSBPManager_CSSBPManager(pCVar10);
          *(CSSBPManager **)puVar2 = pCVar10;
        }
        ((unsigned char *)pCVar10)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
        return 1;
      }
      if (*(CommonDialog **)pCVar12 == (CommonDialog *)0x0) {
        return 0;
      }
      uVar6 = (decltype(uVar6))CommonDialog_update(*(CommonDialog **)pCVar12);
      if (uVar6 < 2) {
        CommonDialog_close(*(CommonDialog **)pCVar12,10);
      }
      uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar12);
      if ((uVar8 & 1) == 0) {
        return 0;
      }
      pCVar7 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
      *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 900;
      if (pCVar7 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar7);
        lift_delete(pCVar7);
      }
      *(undefined8 *)pCVar12 = 0;
      return 0;
    }
    if (iVar5 != 1000) {
      if (iVar5 != 0x3ed) {
        return 0;
      }
      uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar12);
      if ((uVar8 & 1) == 0) {
        return 0;
      }
      pCVar7 = (CommonDialog *)(*(CommonDialog **)pCVar12);
      if (pCVar7 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar7);
        lift_delete(pCVar7);
      }
      *(undefined8 *)pCVar12 = 0;
      pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00433068 to 00433097 has its CatchHandler @ 00433570 */
      CommonDialog_CommonDialog(pCVar7,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar7;
      CommonDialog_createRetryYesNoButton(pCVar7,*(char **)lift_load(&PTR_StrCMenuDLCConnectRetry_00bc2b58, 0, 8),
                 *(char **)((*(unsigned char **)&PTR_StrCMenuDLCConnectRetry_00bc2b58) + 8),
                 *(char **)((*(unsigned char **)&PTR_StrCMenuDLCConnectRetry_00bc2b58) + 0x10),0,1);
LAB_0043324c:
      CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
      *(undefined4 *)(((unsigned char *)self) + 0x204) = 0xffffffff;
      *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 0x3f2;
      return 0;
    }
    if (*(CommonDialog **)pCVar12 != (CommonDialog *)0x0) {
      CommonDialog_close(*(CommonDialog **)pCVar12,10);
    }
    uVar4 = 0x3ed;
  }
  else {
    if (iVar5 < 0x5e1) {
      if (iVar5 != 0x3f2) {
        if (iVar5 != 0x5dc) {
          return 0;
        }
        if (*(CommonDialog **)pCVar12 != (CommonDialog *)0x0) {
          CommonDialog_close(*(CommonDialog **)pCVar12,10);
        }
        uVar4 = 0x5e1;
        goto LAB_004334ec;
      }
      uVar4 = 0;
      if (*(int *)(((unsigned char *)self) + 0x200) == 0) {
LAB_00433368:
        *(undefined4 *)(((unsigned char *)self) + 0x204) = uVar4;
        CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
      }
      else if (*(int *)(((unsigned char *)self) + 0x200) == 1) {
        uVar4 = 2;
        goto LAB_00433368;
      }
      uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar12);
      if ((uVar8 & 1) == 0) {
        return 0;
      }
      pCVar7 = (CommonDialog *)(*(CommonDialog **)pCVar12);
      if (pCVar7 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar7);
        lift_delete(pCVar7);
      }
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
      if (*(int *)(((unsigned char *)self) + 0x204) == 0) {
        uVar4 = 10;
        goto LAB_004334ec;
      }
    }
    else {
      if (iVar5 == 0x5e1) {
        uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar12);
        if ((uVar8 & 1) == 0) {
          return 0;
        }
        pCVar7 = (CommonDialog *)(*(CommonDialog **)pCVar12);
        if (pCVar7 != (CommonDialog *)0x0) {
          CommonDialog_dtor(pCVar7);
          lift_delete(pCVar7);
        }
        *(undefined8 *)pCVar12 = 0;
        pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00433200 to 0043322f has its CatchHandler @ 0043356c */
        CommonDialog_CommonDialog(pCVar7,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                   (CommonDialogTextDispBase *)0x0,0);
        pcVar9 = (char *)(*(char **)lift_load(&PTR_strDLCNoProductTbl_00bc2868, 0, 8));
        *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar7;
        CommonDialog_createLittleLine1OkButton(pCVar7,pcVar9,1);
        goto LAB_0043324c;
      }
      if (iVar5 != 0x5e6) {
        if (iVar5 != 2000) {
          return 0;
        }
        CMenuManager_SoundPlay(1);
        if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
          *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
        return 1;
      }
      if (*(uint *)(((unsigned char *)self) + 0x200) < 2) {
        CommonDialog_close(*(CommonDialog **)pCVar12,10);
      }
LAB_00433288:
      uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar12);
      if ((uVar8 & 1) == 0) {
        return 0;
      }
      pCVar7 = (CommonDialog *)(*(CommonDialog **)pCVar12);
      if (pCVar7 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar7);
        lift_delete(pCVar7);
      }
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
    }
    uVar4 = 2000;
  }
LAB_004334ec:
  *(undefined4 *)(((unsigned char *)self) + 0x1dc) = uVar4;
switchD_00432cc0_caseD_1:
  return 0;
}


static lift_fn_register lift_reg_CMenuDLCProp_shopInit(0x332c30UL, (void *)static_cast<undefined8 (*)(CMenuDLCProp *)>(&CMenuDLCProp_shopInit));
