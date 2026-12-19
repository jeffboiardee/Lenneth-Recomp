#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// recoveryMode @ 0x433f90

/* CMenuDLCProp_recoveryMode() */

undefined8 __thiscall CMenuDLCProp_recoveryMode(CMenuDLCProp *self)

{
  bool bVar1;
  CMenuDLCProp *pCVar2;
  undefined *puVar3;
  uint uVar4;
  int iVar5;
  undefined8 uVar6;
  CommonDialog *pCVar7;
  ulong uVar8;
  char *pcVar9;
  undefined4 uVar10;
  undefined8 *puVar11;
  CSSBPManager *pCVar12;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  iVar5 = *(int *)(((unsigned char *)self) + 0x1dc);
  uVar6 = 0;
  if (iVar5 < 200) {
    pCVar2 = (CMenuDLCProp *)(((unsigned char *)self) + 0x1dc);
    if (iVar5 < 0x50) {
      if (iVar5 < 0x32) {
        if (iVar5 == 0) {
          *(uint32_t *)&DAT_00c23fe8 = (uint32_t)(0);
          *(undefined4 *)(((unsigned char *)self) + 500) = 0;
          *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 0x14;
          return 0;
        }
        if (iVar5 != 0x14) {
          return 0;
        }
        pCVar12 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
        if (pCVar12 == (CSSBPManager *)0x0) {
          pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00433ff0 to 00433ff3 has its CatchHandler @ 004346f0 */
          CSSBPManager_CSSBPManager(pCVar12);
          *(CSSBPManager **)puVar3 = pCVar12;
        }
        ((unsigned char *)pCVar12)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
        pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00434038 to 00434067 has its CatchHandler @ 004346fc */
        CommonDialog_CommonDialog(pCVar7,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                   (CommonDialogTextDispBase *)0x0,0);
        pcVar9 = (char *)(*(char **)lift_load(&PTR_strDLCRecoveryTbl_00bc4708, 0, 8));
        *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar7;
        CommonDialog_createLittleLine1YesNoButton(pCVar7,pcVar9,0,1);
        CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
        uVar10 = 0x32;
        goto LAB_00434654;
      }
      if (iVar5 == 0x32) {
        if (*(CommonDialog **)(((unsigned char *)self) + 200) == (CommonDialog *)0x0) {
          return 0;
        }
        iVar5 = CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 200));
        if (iVar5 == 1) {
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
          uVar6 = (decltype(uVar6))lift_load(&DAT_009ddc48, 0, 8);
LAB_00434690:
          *(undefined8 *)pCVar2 = uVar6;
          return 0;
        }
        if (iVar5 == 0) {
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
          uVar6 = (decltype(uVar6))lift_load(&DAT_009ddc50, 0, 8);
          goto LAB_00434690;
        }
      }
      else {
        if (iVar5 != 0x3c) {
          return 0;
        }
        CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 200));
        uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 200));
        if ((uVar8 & 1) != 0) {
          if (0 < *(int *)(((unsigned char *)self) + 0x1e0)) goto LAB_00434228;
          goto LAB_004345bc;
        }
      }
    }
    else if (iVar5 < 0x96) {
      if (iVar5 != 0x50) {
        if (iVar5 == 100) {
          *(undefined4 *)pCVar2 = 0x96;
          pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00434134 to 00434167 has its CatchHandler @ 004346f8 */
          CommonDialog_CommonDialog(pCVar7,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x10),640.0,360.0,600.0,400.0,
                     14000,false,(CommonDialogTextDispBase *)0x0,0);
          pcVar9 = (char *)(*(char **)lift_load(&PTR_strDLCRecoveryWaitTbl_00bc5b78, 0, 8));
          *(CommonDialog **)(((unsigned char *)self) + 0xd0) = pCVar7;
          CommonDialog_createLittleLine1LoadButton(pCVar7,pcVar9);
          CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0xd0),10);
          return 0;
        }
        return 0;
      }
      iVar5 = CMenuDLCProp_networkConnectCheck(self);
      if (iVar5 == -1) {
        uVar10 = 0x3f2;
LAB_00434630:
        *(undefined4 *)pCVar2 = uVar10;
        return 0;
      }
      if (iVar5 == 1) {
        uVar10 = 100;
        goto LAB_00434630;
      }
    }
    else if (iVar5 == 0x96) {
      CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0xd0));
      iVar5 = lift_load(&DAT_00c23fe8, 0, 8) + 1;
      if (iVar5 == 0x3c) {
        *(uint32_t *)&DAT_00c23fe8 = (uint32_t)(iVar5);
        *(undefined4 *)(((unsigned char *)self) + 500) = 0;
        return 0;
      }
      bVar1 = 0x77 < (*(int32_t *)&DAT_00c23fe8);
      *(uint32_t *)&DAT_00c23fe8 = (uint32_t)(iVar5);
      if (bVar1) {
        iVar5 = RecoveryDLCItem();
        if (iVar5 == 1) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0x1e4) = 0x1;
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0xd0),10);
          *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 0xa0;
          CMenuDLCProp_updateItemList(self);
          return 0;
        }
        if (iVar5 == -1) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0x1e4) = 0x0;
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0xd0),10);
          uVar10 = 0xa0;
          goto LAB_00434654;
        }
        if (iVar5 == -2) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0x1e4) = 0x0;
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0xd0),10);
          uVar10 = 1000;
          goto LAB_00434654;
        }
      }
    }
    else {
      if (iVar5 != 0xa0) {
        return 0;
      }
      CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0xd0));
      uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 0xd0));
      if ((uVar8 & 1) != 0) {
        pCVar7 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0xd0));
        if (pCVar7 != (CommonDialog *)0x0) {
          CommonDialog_dtor(pCVar7);
          lift_delete(pCVar7);
        }
        *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
        if (((unsigned char *)self)[0x1e4] == (unsigned char)0x0) {
          *(undefined4 *)pCVar2 = 500;
          return 0;
        }
        *(undefined4 *)pCVar2 = 200;
        return 0;
      }
    }
    goto LAB_00434624;
  }
  if (iVar5 < 900) {
    if (iVar5 == 200) {
      pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 004342a4 to 004342d3 has its CatchHandler @ 00434704 */
      CommonDialog_CommonDialog(pCVar7,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      puVar11 = (undefined8 *)lift_load(&PTR_strDLCRecoverySuccessTbl_00bc2740, 0, 8);
    }
    else {
      if (iVar5 != 500) {
        if (iVar5 != 700) {
          return 0;
        }
        if (*(CommonDialog **)(((unsigned char *)self) + 200) == (CommonDialog *)0x0) {
          return 0;
        }
        uVar4 = (decltype(uVar4))CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 200));
        if (uVar4 < 2) {
          CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
        }
        uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 200));
        if ((uVar8 & 1) != 0) {
          pCVar7 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
          *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 900;
          goto joined_r0x004340f4;
        }
        goto LAB_00434624;
      }
      pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 004342f8 to 00434327 has its CatchHandler @ 00434700 */
      CommonDialog_CommonDialog(pCVar7,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      puVar11 = (undefined8 *)lift_load(&PTR_strDLCRecoveryFailedTbl_00bc3e10, 0, 8);
    }
    pcVar9 = (char *)*puVar11;
    *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar7;
    CommonDialog_createLittleLine1OkButton(pCVar7,pcVar9,1);
    CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
    uVar10 = 700;
    goto LAB_00434654;
  }
  switch(iVar5) {
  case 1000:
    CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0xd0));
    uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 0xd0));
    if ((uVar8 & 1) != 0) {
      pCVar7 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0xd0));
      if (pCVar7 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar7);
        lift_delete(pCVar7);
      }
      *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
      *(undefined4 *)(((unsigned char *)self) + 0x1dc) = 0x3f2;
      return 0;
    }
    break;
  case 0x3e9:
  case 0x3ea:
  case 0x3eb:
  case 0x3ec:
  case 0x3ed:
  case 0x3ee:
  case 0x3ef:
  case 0x3f0:
  case 0x3f1:
  case 0x3f3:
  case 0x3f4:
  case 0x3f5:
  case 0x3f6:
  case 0x3f7:
  case 0x3f8:
  case 0x3f9:
  case 0x3fa:
  case 0x3fb:
  case 0x3fd:
  case 0x3fe:
  case 0x3ff:
  case 0x400:
  case 0x401:
  case 0x402:
  case 0x403:
  case 0x404:
  case 0x405:
    goto switchD_004341b4_caseD_3e9;
  case 0x3f2:
    pCVar7 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00434514 to 00434543 has its CatchHandler @ 004346f4 */
    CommonDialog_CommonDialog(pCVar7,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
               (CommonDialogTextDispBase *)0x0,0);
    *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar7;
    CommonDialog_createRetryYesNoButton(pCVar7,*(char **)lift_load(&PTR_StrCMenuDLCConnectRetry_00bc2b58, 0, 8),
               *(char **)((*(unsigned char **)&PTR_StrCMenuDLCConnectRetry_00bc2b58) + 8),
               *(char **)((*(unsigned char **)&PTR_StrCMenuDLCConnectRetry_00bc2b58) + 0x10),0,1);
    CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
    uVar10 = 0x3fc;
    goto LAB_00434654;
  case 0x3fc:
    iVar5 = CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 200));
    if (iVar5 == 1) {
      pCVar7 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
      uVar10 = 2;
    }
    else {
      if (iVar5 != 0) {
        *(undefined4 *)(((unsigned char *)self) + 0x1e0) = 0xffffffff;
        return 0;
      }
      pCVar7 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
      uVar10 = 1;
    }
    *(undefined4 *)(((unsigned char *)self) + 0x1e0) = uVar10;
    CommonDialog_close(pCVar7,10);
    uVar10 = 0x406;
LAB_00434654:
    *(undefined4 *)(((unsigned char *)self) + 0x1dc) = uVar10;
    return 0;
  case 0x406:
    CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 200));
    uVar8 = (decltype(uVar8))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 200));
    if ((uVar8 & 1) != 0) {
      if (*(int *)(((unsigned char *)self) + 0x1e0) == 1) {
LAB_00434228:
        uVar10 = 0x50;
        *(undefined4 *)(((unsigned char *)self) + 500) = 0;
      }
      else {
LAB_004345bc:
        uVar10 = 900;
      }
      pCVar7 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
      *(undefined4 *)(((unsigned char *)self) + 0x1dc) = uVar10;
joined_r0x004340f4:
      if (pCVar7 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar7);
        lift_delete(pCVar7);
      }
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
      return 0;
    }
    break;
  default:
    if (iVar5 == 900) {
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
      puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
      pCVar12 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
      if (pCVar12 == (CSSBPManager *)0x0) {
        pCVar12 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004344c8 to 004344cb has its CatchHandler @ 004346ec */
        CSSBPManager_CSSBPManager(pCVar12);
        *(CSSBPManager **)puVar3 = pCVar12;
      }
      uVar6 = 1;
      ((unsigned char *)pCVar12)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
    }
    goto switchD_004341b4_caseD_3e9;
  }
LAB_00434624:
  uVar6 = 0;
switchD_004341b4_caseD_3e9:
  return uVar6;
}


static lift_fn_register lift_reg_CMenuDLCProp_recoveryMode(0x333f90UL, (void *)static_cast<undefined8 (*)(CMenuDLCProp *)>(&CMenuDLCProp_recoveryMode));
