#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0043db64(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_0043db64");
// Action @ 0x43ddf0

/* CMenuCloud_Action() */

void __thiscall CMenuCloud_Action(CMenuCloud *self)

{
  long lVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  ulong uVar6;
  undefined8 *puVar7;
  CommonDialog *pCVar8;
  void *pvVar9;
  StSaveData *this_00;
  unsigned char CVar10;
  undefined4 uVar11;
  undefined8 *puVar12;
  CSSBPManager *pCVar13;
  long lVar14;
  CVPDataBase *pCVar15;
  void *pvVar16;
  CMenuCloud *pCVar17;
  long lVar18;
  CMenuCloud *pCVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  undefined8 uVar26;
  undefined1 auStack_158 [256];
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  uVar6 = (decltype(uVar6))CMenuBase_basicAction((CMenuBase *)self);
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  if (((uVar6 & 1) == 0) || (((unsigned char *)self)[0x4c] == (unsigned char)0x0)) goto switchD_0043de78_caseD_3;
  if (((unsigned char *)self)[0xeb] == (unsigned char)0x0) {
    uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
    if (((uVar6 & 1) == 0) && (uVar6 = (decltype(uVar6))CMenuManager_IsButtonCancel(), (uVar6 & 1) == 0)) {
      uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x88));
      if ((uVar6 & 1) == 0) {
        uVar6 = (decltype(uVar6))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x80));
        if ((uVar6 & 1) != 0) {
          CMenuManager_SoundPlay(0);
          *(unsigned char *)((char *)((unsigned char *)self) + 0xeb) = 0x1;
          *(undefined4 *)(((unsigned char *)self) + 0xa0) = 0;
          uVar6 = (decltype(uVar6))fine_lib_Lib_DeviceSystem_isCloudAble();
          pCVar8 = (CommonDialog *)(lift_new(0x2f0));
          if ((uVar6 & 1) == 0) {
                    /* try { // try from 0043ebb0 to 0043ebe7 has its CatchHandler @ 0043eff4 */
            CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,
                       false,(CommonDialogTextDispBase *)0x0,0);
            *(CommonDialog **)(((unsigned char *)self) + 0x98) = pCVar8;
            CommonDialog_createLittleLine3OkButtonLong(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloudError_00bc39f8, 0, 8),
                       *(char **)((*(unsigned char **)&PTR_StrCMenuCloudError_00bc39f8) + 8),
                       *(char **)((*(unsigned char **)&PTR_StrCMenuCloudError_00bc39f8) + 0x10),1);
            CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0x98),10);
            *(undefined4 *)(((unsigned char *)self) + 0xa0) = 100;
          }
          else {
                    /* try { // try from 0043e2d4 to 0043e30b has its CatchHandler @ 0043eff8 */
            CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,
                       false,(CommonDialogTextDispBase *)0x0,0);
            *(CommonDialog **)(((unsigned char *)self) + 0x98) = pCVar8;
            CommonDialog_createLittleLine4YesNoButton(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud10_DOWN_00bc1780, 0, 8),
                       *(char **)((*(unsigned char **)&PTR_StrCMenuCloud10_DOWN_00bc1780) + 8),
                       *(char **)((*(unsigned char **)&PTR_StrCMenuCloud10_DOWN_00bc1780) + 0x10),
                       *(char **)((*(unsigned char **)&PTR_StrCMenuCloud10_DOWN_00bc1780) + 0x18),1,2);
            CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0x98),10);
          }
          *(unsigned char *)((char *)((unsigned char *)self) + 0xe8) = 0x0;
          *(unsigned char *)((char *)((unsigned char *)self) + 0xea) = 0x0;
          pCVar13 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
          if (pCVar13 == (CSSBPManager *)0x0) {
            pCVar13 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043ec38 to 0043ec3b has its CatchHandler @ 0043efcc */
            CSSBPManager_CSSBPManager(pCVar13);
            *(CSSBPManager **)puVar3 = pCVar13;
          }
          ((unsigned char *)pCVar13)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
        }
      }
      else {
        CMenuManager_SoundPlay(0);
        *(unsigned char *)((char *)((unsigned char *)self) + 0xeb) = 0x1;
        *(undefined4 *)(((unsigned char *)self) + 0xa0) = 0;
        uVar6 = (decltype(uVar6))fine_lib_Lib_DeviceSystem_isCloudAble();
        pCVar8 = (CommonDialog *)(lift_new(0x2f0));
        if ((uVar6 & 1) == 0) {
                    /* try { // try from 0043e340 to 0043e377 has its CatchHandler @ 0043f000 */
          CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
                     (CommonDialogTextDispBase *)0x0,0);
          *(CommonDialog **)(((unsigned char *)self) + 0x98) = pCVar8;
          CommonDialog_createLittleLine3OkButtonLong(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloudError_00bc39f8, 0, 8),
                     *(char **)((*(unsigned char **)&PTR_StrCMenuCloudError_00bc39f8) + 8),
                     *(char **)((*(unsigned char **)&PTR_StrCMenuCloudError_00bc39f8) + 0x10),1);
          CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0x98),10);
          *(undefined4 *)(((unsigned char *)self) + 0xa0) = 100;
        }
        else {
                    /* try { // try from 0043e224 to 0043e25b has its CatchHandler @ 0043f004 */
          CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
                     (CommonDialogTextDispBase *)0x0,0);
          *(CommonDialog **)(((unsigned char *)self) + 0x98) = pCVar8;
          CommonDialog_createLittleLine4YesNoButton(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud10_UP_00bc5a10, 0, 8),
                     *(char **)((*(unsigned char **)&PTR_StrCMenuCloud10_UP_00bc5a10) + 8),
                     *(char **)((*(unsigned char **)&PTR_StrCMenuCloud10_UP_00bc5a10) + 0x10),
                     *(char **)((*(unsigned char **)&PTR_StrCMenuCloud10_UP_00bc5a10) + 0x18),1,2);
          CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 0x98),10);
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0xe8) = 0x1;
        *(unsigned char *)((char *)((unsigned char *)self) + 0xea) = 0x0;
        pCVar13 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
        if (pCVar13 == (CSSBPManager *)0x0) {
          pCVar13 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043e3cc to 0043e3cf has its CatchHandler @ 0043effc */
          CSSBPManager_CSSBPManager(pCVar13);
          *(CSSBPManager **)puVar3 = pCVar13;
        }
        ((unsigned char *)pCVar13)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
      }
    }
    else {
      CMenuManager_SoundPlay(1);
      if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
        *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    }
    goto switchD_0043de78_caseD_3;
  }
  pCVar19 = (CMenuCloud *)(((unsigned char *)self) + 0x98);
  if (*(CommonDialog **)pCVar19 == (CommonDialog *)0x0) goto switchD_0043de78_caseD_3;
  iVar4 = CommonDialog_update(*(CommonDialog **)pCVar19);
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar17 = (CMenuCloud *)(((unsigned char *)self) + 0xa0);
  switch(*(undefined4 *)pCVar17) {
  case 0:
    if (iVar4 == 2) goto LAB_0043ef40;
    if (iVar4 != 1) break;
    uVar11 = 1;
    goto LAB_0043ef44;
  case 1:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) != 0) {
      pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
      if (pCVar8 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar8);
        lift_delete(pCVar8);
      }
      *(undefined8 *)pCVar19 = 0;
      pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043e454 to 0043e487 has its CatchHandler @ 0043eff0 */
      CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      *(CommonDialog **)pCVar19 = pCVar8;
      CommonDialog_createLittleLine2LoadButtonClose(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud20_00bc4c90, 0, 8),
                 *(char **)((*(unsigned char **)&PTR_StrCMenuCloud20_00bc4c90) + 8),2);
      CommonDialog_open(*(CommonDialog **)pCVar19,10);
      *(undefined8 *)pCVar17 = (decltype(pCVar17))lift_load(&DAT_009ddb30, 0, 8);
    }
    break;
  case 2:
    iVar5 = *(int *)(((unsigned char *)self) + 0xa4);
    if (iVar5 == 0x14) {
      iVar5 = fine_lib_Lib_DeviceSystem_checkCloudData();
      if (iVar5 == -3) {
LAB_0043ecc0:
        CommonDialog_close(*(CommonDialog **)pCVar19,10);
        *(undefined4 *)pCVar17 = 0x5a;
LAB_0043ecd4:
        iVar5 = *(int *)(((unsigned char *)self) + 0xa4);
        goto LAB_0043ecd8;
      }
      iVar5 = fine_lib_Lib_DeviceSystem_checkCloudData();
      if (((iVar5 != -2) && (iVar5 = fine_lib_Lib_DeviceSystem_checkCloudData(), iVar5 != 2)) &&
         (iVar5 = fine_lib_Lib_DeviceSystem_checkCloudData(), iVar5 != 3)) goto LAB_0043ecd4;
      lVar14 = (decltype(lVar14))fine_lib_Lib_DeviceSystem_getCloudData("");
      if ((lVar14 == 0) || (iVar5 = fine_lib_Lib_DeviceSystem_getCloudDataSize(), iVar5 != 0x7254)
         ) {
        CVar10 = (unsigned char)0x0;
      }
      else {
        pvVar16 = *(void **)(((unsigned char *)self) + 0xa8);
        pvVar9 = (void *)fine_lib_Lib_DeviceSystem_getCloudData("");
        memcpy(pvVar16,pvVar9,0x7254);
        CVar10 = (unsigned char)0x1;
      }
      ((unsigned char *)self)[0xea] = CVar10;
      *(undefined4 *)(((unsigned char *)self) + 0xa4) = 0x1e;
LAB_0043ef10:
      if (((unsigned char *)self)[0xe8] == (unsigned char)0x0) {
        if (((unsigned char *)self)[0xea] == (unsigned char)0x0) {
          uVar11 = 0x32;
          goto LAB_0043ef44;
        }
        uVar11 = 0x2b;
      }
      else {
        uVar11 = 0x21;
      }
      *(undefined4 *)pCVar17 = uVar11;
      *(undefined4 *)(((unsigned char *)self) + 0xa4) = 0;
    }
    else if (iVar5 == 10) {
      fine_lib_Lib_DeviceSystem_initCloudState();
      pvVar9 = malloc(0x7254);
      *(void **)(((unsigned char *)self) + 0xa8) = pvVar9;
      memset(pvVar9,0,0x7254);
      fine_lib_Lib_DeviceSystem_loadCloudData("");
      *(undefined4 *)(((unsigned char *)self) + 0xa4) = 0x14;
    }
    else {
      if (iVar5 == 0) {
        uVar6 = (decltype(uVar6))fine_lib_Lib_DeviceSystem_isCloudAble();
        if ((uVar6 & 1) != 0) {
          *(undefined4 *)(((unsigned char *)self) + 0xa4) = 10;
          fine_lib_Lib_DeviceSystem_initCloudState();
          goto LAB_0043ecd4;
        }
        goto LAB_0043ecc0;
      }
LAB_0043ecd8:
      if (iVar5 == 0x1e) goto LAB_0043ef10;
    }
    if (iVar4 != 2) break;
    goto LAB_0043ef40;
  case 0x1e:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) != 0) {
      pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
      if (pCVar8 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar8);
        lift_delete(pCVar8);
      }
      *(undefined8 *)pCVar19 = 0;
      pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043e530 to 0043e563 has its CatchHandler @ 0043efec */
      CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      *(CommonDialog **)pCVar19 = pCVar8;
      CommonDialog_createLittleLine2YesNoButton(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud30_00bc1588, 0, 8),
                 *(char **)((*(unsigned char **)&PTR_StrCMenuCloud30_00bc1588) + 8),1,2);
      CommonDialog_open(*(CommonDialog **)pCVar19,10);
      *(undefined4 *)pCVar17 = 0x1f;
    }
    break;
  case 0x1f:
    if (iVar4 != 2) {
      if (iVar4 == 1) {
        CommonDialog_close(*(CommonDialog **)pCVar19,10);
        *(undefined4 *)pCVar17 = 0x20;
      }
      break;
    }
    goto LAB_0043eb98;
  case 0x20:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) != 0) {
      pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
      if (pCVar8 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar8);
        lift_delete(pCVar8);
      }
      *(undefined8 *)pCVar19 = 0;
      pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043e604 to 0043e637 has its CatchHandler @ 0043efe8 */
      CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      *(CommonDialog **)pCVar19 = pCVar8;
      CommonDialog_createLittleLine1LoadButton(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud50_00bc2800, 0, 8));
      CommonDialog_open(*(CommonDialog **)pCVar19,10);
      *(undefined8 *)pCVar17 = (decltype(pCVar17))lift_load(&DAT_009e2a78, 0, 8);
    }
    break;
  case 0x21:
    if (*(int *)(((unsigned char *)self) + 0xa4) == 1) {
      iVar4 = fine_lib_Lib_DeviceSystem_checkCloudData();
      if (iVar4 == -2) {
        CommonDialog_close(*(CommonDialog **)pCVar19,10);
        *(undefined8 *)pCVar17 = (decltype(pCVar17))lift_load(&DAT_009e2a70, 0, 8);
      }
      else {
        iVar4 = fine_lib_Lib_DeviceSystem_checkCloudData();
        if (iVar4 == 1) {
          CommonDialog_close(*(CommonDialog **)pCVar19,10);
          *(undefined8 *)pCVar17 = (decltype(pCVar17))lift_load(&DAT_009e2a68, 0, 8);
        }
      }
      break;
    }
    if (*(int *)(((unsigned char *)self) + 0xa4) != 0) break;
    fine_lib_Lib_DeviceSystem_initCloudState();
    lVar14 = 0;
    pCVar19 = (CMenuCloud *)(((unsigned char *)self) + 0xb0);
    lVar18 = 0x294;
    do {
      puVar12 = (undefined8 *)(*(undefined8 **)pCVar19);
      puVar7 = (undefined8 *)(*(long *)(((unsigned char *)self) + 0xa8) + lVar14);
      if (puVar12 == (undefined8 *)0x0) {
        *(undefined8 *)((long)puVar7 + 0xd4) = 0;
        *(undefined8 *)((long)puVar7 + 0xcc) = 0;
        puVar7[0x17] = (undefined8)(0);
        puVar7[0x16] = (undefined8)(0);
        puVar7[0x19] = (undefined8)(0);
        puVar7[0x18] = (undefined8)(0);
        puVar7[0x13] = (undefined8)(0);
        puVar7[0x12] = (undefined8)(0);
        puVar7[0x15] = (undefined8)(0);
        puVar7[0x14] = (undefined8)(0);
        puVar7[0xf] = (undefined8)(0);
        puVar7[0xe] = (undefined8)(0);
        puVar7[0x11] = (undefined8)(0);
        puVar7[0x10] = (undefined8)(0);
        puVar7[0xb] = (undefined8)(0);
        puVar7[10] = (undefined8)(0);
        puVar7[0xd] = (undefined8)(0);
        puVar7[0xc] = (undefined8)(0);
        puVar7[7] = (undefined8)(0);
        puVar7[6] = (undefined8)(0);
        puVar7[9] = (undefined8)(0);
        puVar7[8] = (undefined8)(0);
        puVar7[3] = (undefined8)(0);
        puVar7[2] = (undefined8)(0);
        puVar7[5] = (undefined8)(0);
        puVar7[4] = (undefined8)(0);
        puVar7[1] = (undefined8)(0);
        *puVar7 = (undefined8)(0);
      }
      else {
        uVar20 = *puVar12;
        uVar22 = puVar12[3];
        uVar21 = puVar12[2];
        puVar7[1] = (undefined8)(puVar12[1]);
        *puVar7 = (undefined8)(uVar20);
        puVar7[3] = (undefined8)(uVar22);
        puVar7[2] = (undefined8)(uVar21);
        uVar20 = puVar12[8];
        uVar22 = puVar12[0xb];
        uVar21 = puVar12[10];
        uVar24 = puVar12[5];
        uVar23 = puVar12[4];
        uVar26 = puVar12[7];
        uVar25 = puVar12[6];
        puVar7[9] = (undefined8)(puVar12[9]);
        puVar7[8] = (undefined8)(uVar20);
        puVar7[0xb] = (undefined8)(uVar22);
        puVar7[10] = (undefined8)(uVar21);
        puVar7[5] = (undefined8)(uVar24);
        puVar7[4] = (undefined8)(uVar23);
        puVar7[7] = (undefined8)(uVar26);
        puVar7[6] = (undefined8)(uVar25);
        uVar20 = puVar12[0x10];
        uVar22 = puVar12[0x13];
        uVar21 = puVar12[0x12];
        uVar24 = puVar12[0xd];
        uVar23 = puVar12[0xc];
        uVar26 = puVar12[0xf];
        uVar25 = puVar12[0xe];
        puVar7[0x11] = (undefined8)(puVar12[0x11]);
        puVar7[0x10] = (undefined8)(uVar20);
        puVar7[0x13] = (undefined8)(uVar22);
        puVar7[0x12] = (undefined8)(uVar21);
        puVar7[0xd] = (undefined8)(uVar24);
        puVar7[0xc] = (undefined8)(uVar23);
        puVar7[0xf] = (undefined8)(uVar26);
        puVar7[0xe] = (undefined8)(uVar25);
        uVar20 = *(undefined8 *)((long)puVar12 + 0xcc);
        uVar26 = puVar12[0x17];
        uVar25 = puVar12[0x16];
        uVar22 = puVar12[0x19];
        uVar21 = puVar12[0x18];
        uVar24 = puVar12[0x15];
        uVar23 = puVar12[0x14];
        *(undefined8 *)((long)puVar7 + 0xd4) = *(undefined8 *)((long)puVar12 + 0xd4);
        *(undefined8 *)((long)puVar7 + 0xcc) = uVar20;
        puVar7[0x17] = (undefined8)(uVar26);
        puVar7[0x16] = (undefined8)(uVar25);
        puVar7[0x19] = (undefined8)(uVar22);
        puVar7[0x18] = (undefined8)(uVar21);
        puVar7[0x15] = (undefined8)(uVar24);
        puVar7[0x14] = (undefined8)(uVar23);
      }
      if (*(void **)(((unsigned char *)pCVar19) + 0x18) == (void *)0x0) {
        memset((void *)(*(long *)(((unsigned char *)self) + 0xa8) + lVar18),0,0x2364);
      }
      else {
        memcpy((void *)(*(long *)(((unsigned char *)self) + 0xa8) + lVar18),*(void **)(((unsigned char *)pCVar19) + 0x18),0x2364);
      }
      lVar14 = lVar14 + 0xdc;
      pCVar19 = (CMenuCloud *)(((unsigned char *)pCVar19) + 8);
      lVar18 = lVar18 + 0x2364;
    } while (lVar14 != 0x294);
    if (*(void **)(((unsigned char *)self) + 0xe0) == (void *)0x0) {
      memset((void *)(*(long *)(((unsigned char *)self) + 0xa8) + 0x6cc0),0,0x594);
    }
    else {
      memcpy((void *)(*(long *)(((unsigned char *)self) + 0xa8) + 0x6cc0),*(void **)(((unsigned char *)self) + 0xe0),0x594);
    }
    fine_lib_Lib_DeviceSystem_saveCloudData("",*(char **)(((unsigned char *)self) + 0xa8),0x7254);
    goto LAB_0043ee84;
  case 0x22:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) == 0) break;
    pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
    if (pCVar8 != (CommonDialog *)0x0) {
      CommonDialog_dtor(pCVar8);
      lift_delete(pCVar8);
    }
    *(undefined8 *)pCVar19 = 0;
    pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043e780 to 0043e7b3 has its CatchHandler @ 0043efe4 */
    CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
               (CommonDialogTextDispBase *)0x0,0);
    *(CommonDialog **)pCVar19 = pCVar8;
    puVar7 = (undefined8 *)lift_load(&PTR_StrCMenuCloud34_00bc46c8, 0, 8);
    goto LAB_0043ea18;
  case 0x28:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) != 0) {
      pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
      if (pCVar8 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar8);
        lift_delete(pCVar8);
      }
      *(undefined8 *)pCVar19 = 0;
      pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043e804 to 0043e837 has its CatchHandler @ 0043efe0 */
      CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      *(CommonDialog **)pCVar19 = pCVar8;
      CommonDialog_createLittleLine2YesNoButton(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud40_00bc3d80, 0, 8),
                 *(char **)((*(unsigned char **)&PTR_StrCMenuCloud40_00bc3d80) + 8),1,2);
      CommonDialog_open(*(CommonDialog **)pCVar19,10);
      *(undefined4 *)pCVar17 = 0x29;
    }
    break;
  case 0x29:
    if (iVar4 != 2) {
      if (iVar4 == 1) {
        CommonDialog_close(*(CommonDialog **)pCVar19,10);
        *(undefined4 *)pCVar17 = 0x2a;
      }
      break;
    }
LAB_0043eb98:
    CommonDialog_close(*(CommonDialog **)pCVar19,10);
    *(undefined4 *)pCVar17 = 0xffffffff;
    break;
  case 0x2a:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) != 0) {
      pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
      if (pCVar8 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar8);
        lift_delete(pCVar8);
      }
      *(undefined8 *)pCVar19 = 0;
      pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043e8d8 to 0043e90b has its CatchHandler @ 0043efdc */
      CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      *(CommonDialog **)pCVar19 = pCVar8;
      CommonDialog_createLittleLine1LoadButton(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud50_00bc2800, 0, 8));
      CommonDialog_open(*(CommonDialog **)pCVar19,10);
      *(undefined8 *)pCVar17 = (decltype(pCVar17))lift_load(&DAT_009e2a60, 0, 8);
    }
    break;
  case 0x2b:
    switch(*(undefined4 *)(((unsigned char *)self) + 0xa4)) {
    case 0:
      pCVar15 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (pCVar15 == (CVPDataBase *)0x0) {
        pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043e980 to 0043e983 has its CatchHandler @ 0043efc4 */
        CVPDataBase_CVPDataBase(pCVar15);
        *(CVPDataBase **)puVar2 = pCVar15;
      }
      pvVar9 = *(void **)(((unsigned char *)self) + 0xa8);
      iVar4 = 1;
      pvVar16 = (void *)((long)pvVar9 + 0x294);
      goto LAB_0043ed90;
    case 1:
      pCVar15 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (pCVar15 == (CVPDataBase *)0x0) {
        pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043ed3c to 0043ed3f has its CatchHandler @ 0043efc0 */
        CVPDataBase_CVPDataBase(pCVar15);
        *(CVPDataBase **)puVar2 = pCVar15;
      }
      lVar14 = *(long *)(((unsigned char *)self) + 0xa8);
      lVar18 = 0x25f8;
      iVar4 = 2;
      pvVar9 = (void *)(lVar14 + 0xdc);
      break;
    case 2:
      pCVar15 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (pCVar15 == (CVPDataBase *)0x0) {
        pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043ed74 to 0043ed77 has its CatchHandler @ 0043efbc */
        CVPDataBase_CVPDataBase(pCVar15);
        *(CVPDataBase **)puVar2 = pCVar15;
      }
      lVar14 = *(long *)(((unsigned char *)self) + 0xa8);
      lVar18 = 0x495c;
      iVar4 = 3;
      pvVar9 = (void *)(lVar14 + 0x1b8);
      break;
    case 3:
      pCVar15 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (pCVar15 == (CVPDataBase *)0x0) {
        pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043edb8 to 0043edbb has its CatchHandler @ 0043efb8 */
        CVPDataBase_CVPDataBase(pCVar15);
        *(CVPDataBase **)puVar2 = pCVar15;
      }
      CVPDataBase_OverWriteSystemSaveData(pCVar15,0,(void *)(*(long *)(((unsigned char *)self) + 0xa8) + 0x6cc0));
      puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
      if (*(long *)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8) == 0) {
        this_00 = (StSaveData *)(lift_new(0x594));
        CVPSystemData_StSaveData_StSaveData(this_00);
        *(StSaveData **)puVar3 = this_00;
      }
      CVPSystemData_Load();
      pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
      if (pCVar15 == (CVPDataBase *)0x0) {
        pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043ee18 to 0043ee1b has its CatchHandler @ 0043efb4 */
        CVPDataBase_CVPDataBase(pCVar15);
        *(CVPDataBase **)puVar2 = pCVar15;
      }
      CVPDataBase_UpdateStorageSaveData(pCVar15);
      CommonDialog_close(*(CommonDialog **)pCVar19,10);
      *(undefined8 *)pCVar17 = (decltype(pCVar17))lift_load(&DAT_009e2a58, 0, 8);
    default:
      goto switchD_0043de78_caseD_3;
    }
    pvVar16 = (void *)(lVar14 + lVar18);
LAB_0043ed90:
    CVPDataBase_OverWriteSaveData(pCVar15,iVar4,pvVar9,pvVar16);
LAB_0043ee84:
    *(int *)(((unsigned char *)self) + 0xa4) = *(int *)(((unsigned char *)self) + 0xa4) + 1;
    break;
  case 0x2c:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) == 0) break;
    pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
    if (pCVar8 != (CommonDialog *)0x0) {
      CommonDialog_dtor(pCVar8);
      lift_delete(pCVar8);
    }
    *(undefined8 *)pCVar19 = 0;
    pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043e9d8 to 0043ea0b has its CatchHandler @ 0043efd8 */
    CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
               (CommonDialogTextDispBase *)0x0,0);
    *(CommonDialog **)pCVar19 = pCVar8;
    puVar7 = (undefined8 *)lift_load(&PTR_StrCMenuCloud80_00bc1858, 0, 8);
LAB_0043ea18:
    CommonDialog_createLittleLine1OkButton(pCVar8,(char *)*puVar7,2);
    goto LAB_0043eb54;
  case 0x32:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) == 0) break;
    pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
    if (pCVar8 != (CommonDialog *)0x0) {
      CommonDialog_dtor(pCVar8);
      lift_delete(pCVar8);
    }
    *(undefined8 *)pCVar19 = 0;
    pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043ea6c to 0043ea9f has its CatchHandler @ 0043efd4 */
    CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
               (CommonDialogTextDispBase *)0x0,0);
    *(CommonDialog **)pCVar19 = pCVar8;
    CommonDialog_createLittleLine2OkButton(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud91_00bc0f70, 0, 8),
               *(char **)((*(unsigned char **)&PTR_StrCMenuCloud91_00bc0f70) + 8),2);
    goto LAB_0043eb54;
  case 0x5a:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) == 0) break;
    pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
    if (pCVar8 != (CommonDialog *)0x0) {
      CommonDialog_dtor(pCVar8);
      lift_delete(pCVar8);
    }
    *(undefined8 *)pCVar19 = 0;
    pCVar8 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0043eb00 to 0043eb33 has its CatchHandler @ 0043efd0 */
    CommonDialog_CommonDialog(pCVar8,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,548.0,320.0,11000,false,
               (CommonDialogTextDispBase *)0x0,0);
    *(CommonDialog **)pCVar19 = pCVar8;
    CommonDialog_createLittleLine3OkButtonLong(pCVar8,*(char **)lift_load(&PTR_StrCMenuCloud90_00bc4cf8, 0, 8),
               *(char **)((*(unsigned char **)&PTR_StrCMenuCloud90_00bc4cf8) + 8),
               *(char **)((*(unsigned char **)&PTR_StrCMenuCloud90_00bc4cf8) + 0x10),2);
LAB_0043eb54:
    CommonDialog_open(*(CommonDialog **)pCVar19,10);
    *(undefined4 *)pCVar17 = 0;
    break;
  case 100:
    if (iVar4 != 2) {
      if (iVar4 != 1) break;
      if (((PTR_singleton_00bc3b70 & 1) == 0) &&
         (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3b70, 0, 8)), puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc59b8, 0, 8),
         iVar4 != 0)) {
        memset((*(unsigned char **)&PTR_singleton_00bc59b8) + 8,0,0x420);
        lift_cxa_atexit(lift_load(&PTR__Lib_GameCenterManager_00bc3408, 0, 8),puVar3,&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc3b70, 0, 8));
      }
      fine_lib_Lib_GameCenterManager_Login();
    }
LAB_0043ef40:
    uVar11 = 0xffffffff;
LAB_0043ef44:
    *(undefined4 *)pCVar17 = uVar11;
    CommonDialog_close(*(CommonDialog **)pCVar19,10);
    break;
  case 0xffffffff:
    uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)pCVar19);
    if ((uVar6 & 1) != 0) {
      pCVar8 = (CommonDialog *)(*(CommonDialog **)pCVar19);
      if (pCVar8 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar8);
        lift_delete(pCVar8);
      }
      *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
      *(undefined4 *)(((unsigned char *)self) + 0xa0) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0xeb) = 0x0;
      pCVar13 = (CSSBPManager *)(*(CSSBPManager **)puVar3);
      if (pCVar13 == (CSSBPManager *)0x0) {
        pCVar13 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043dec0 to 0043dec3 has its CatchHandler @ 0043efc8 */
        CSSBPManager_CSSBPManager(pCVar13);
        *(CSSBPManager **)puVar3 = pCVar13;
      }
      ((unsigned char *)pCVar13)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
      if (*(void **)(((unsigned char *)self) + 0xb0) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 0xb0));
        *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
      }
      if (*(void **)(((unsigned char *)self) + 0xb8) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 0xb8));
        *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
      }
      if (*(void **)(((unsigned char *)self) + 0xc0) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 0xc0));
        *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
      }
      if (*(void **)(((unsigned char *)self) + 200) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 200));
        *(undefined8 *)(((unsigned char *)self) + 200) = 0;
      }
      if (*(void **)(((unsigned char *)self) + 0xd0) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 0xd0));
        *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
      }
      if (*(void **)(((unsigned char *)self) + 0xd8) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 0xd8));
        *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
      }
      if (*(void **)(((unsigned char *)self) + 0xe0) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 0xe0));
        *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
      }
      if (*(void **)(((unsigned char *)self) + 0xa8) != (void *)0x0) {
        free(*(void **)(((unsigned char *)self) + 0xa8));
        *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x0;
      puVar7 = (undefined8 *)(malloc(0xdc));
      *(undefined8 **)(((unsigned char *)self) + 0xb0) = puVar7;
      puVar7[1] = (undefined8)(0);
      *puVar7 = (undefined8)(0);
      puVar7[3] = (undefined8)(0);
      puVar7[2] = (undefined8)(0);
      puVar7[5] = (undefined8)(0);
      puVar7[4] = (undefined8)(0);
      puVar7[7] = (undefined8)(0);
      puVar7[6] = (undefined8)(0);
      puVar7[9] = (undefined8)(0);
      puVar7[8] = (undefined8)(0);
      puVar7[0xb] = (undefined8)(0);
      puVar7[10] = (undefined8)(0);
      puVar7[0xd] = (undefined8)(0);
      puVar7[0xc] = (undefined8)(0);
      puVar7[0xf] = (undefined8)(0);
      puVar7[0xe] = (undefined8)(0);
      puVar7[0x11] = (undefined8)(0);
      puVar7[0x10] = (undefined8)(0);
      puVar7[0x13] = (undefined8)(0);
      puVar7[0x12] = (undefined8)(0);
      puVar7[0x15] = (undefined8)(0);
      puVar7[0x14] = (undefined8)(0);
      puVar7[0x17] = (undefined8)(0);
      puVar7[0x16] = (undefined8)(0);
      puVar7[0x19] = (undefined8)(0);
      puVar7[0x18] = (undefined8)(0);
      *(undefined8 *)((long)puVar7 + 0xd4) = 0;
      *(undefined8 *)((long)puVar7 + 0xcc) = 0;
      pvVar9 = malloc(0x2364);
      *(void **)(((unsigned char *)self) + 200) = pvVar9;
      memset(pvVar9,0,0x2364);
      FUN_0043db64(auStack_158);
      lVar14 = (decltype(lVar14))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xb0),auStack_158,0);
      FUN_0043db64(auStack_158);
      lVar18 = (decltype(lVar18))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 200),auStack_158,0);
      if ((lVar14 != 0) && (lVar18 != 0)) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x1;
      }
      puVar7 = (undefined8 *)(malloc(0xdc));
      *(undefined8 **)(((unsigned char *)self) + 0xb8) = puVar7;
      puVar7[1] = (undefined8)(0);
      *puVar7 = (undefined8)(0);
      puVar7[3] = (undefined8)(0);
      puVar7[2] = (undefined8)(0);
      puVar7[5] = (undefined8)(0);
      puVar7[4] = (undefined8)(0);
      puVar7[7] = (undefined8)(0);
      puVar7[6] = (undefined8)(0);
      puVar7[9] = (undefined8)(0);
      puVar7[8] = (undefined8)(0);
      puVar7[0xb] = (undefined8)(0);
      puVar7[10] = (undefined8)(0);
      puVar7[0xd] = (undefined8)(0);
      puVar7[0xc] = (undefined8)(0);
      puVar7[0xf] = (undefined8)(0);
      puVar7[0xe] = (undefined8)(0);
      puVar7[0x11] = (undefined8)(0);
      puVar7[0x10] = (undefined8)(0);
      puVar7[0x13] = (undefined8)(0);
      puVar7[0x12] = (undefined8)(0);
      puVar7[0x15] = (undefined8)(0);
      puVar7[0x14] = (undefined8)(0);
      puVar7[0x17] = (undefined8)(0);
      puVar7[0x16] = (undefined8)(0);
      puVar7[0x19] = (undefined8)(0);
      puVar7[0x18] = (undefined8)(0);
      *(undefined8 *)((long)puVar7 + 0xd4) = 0;
      *(undefined8 *)((long)puVar7 + 0xcc) = 0;
      pvVar9 = malloc(0x2364);
      *(void **)(((unsigned char *)self) + 0xd0) = pvVar9;
      memset(pvVar9,0,0x2364);
      FUN_0043db64(auStack_158);
      lVar14 = (decltype(lVar14))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xb8),auStack_158,0);
      FUN_0043db64(auStack_158);
      lVar18 = (decltype(lVar18))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xd0),auStack_158,0);
      if ((lVar14 != 0) && (lVar18 != 0)) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x1;
      }
      puVar7 = (undefined8 *)(malloc(0xdc));
      *(undefined8 **)(((unsigned char *)self) + 0xc0) = puVar7;
      puVar7[1] = (undefined8)(0);
      *puVar7 = (undefined8)(0);
      puVar7[3] = (undefined8)(0);
      puVar7[2] = (undefined8)(0);
      puVar7[5] = (undefined8)(0);
      puVar7[4] = (undefined8)(0);
      puVar7[7] = (undefined8)(0);
      puVar7[6] = (undefined8)(0);
      puVar7[9] = (undefined8)(0);
      puVar7[8] = (undefined8)(0);
      puVar7[0xb] = (undefined8)(0);
      puVar7[10] = (undefined8)(0);
      puVar7[0xd] = (undefined8)(0);
      puVar7[0xc] = (undefined8)(0);
      puVar7[0xf] = (undefined8)(0);
      puVar7[0xe] = (undefined8)(0);
      puVar7[0x11] = (undefined8)(0);
      puVar7[0x10] = (undefined8)(0);
      puVar7[0x13] = (undefined8)(0);
      puVar7[0x12] = (undefined8)(0);
      puVar7[0x15] = (undefined8)(0);
      puVar7[0x14] = (undefined8)(0);
      puVar7[0x17] = (undefined8)(0);
      puVar7[0x16] = (undefined8)(0);
      puVar7[0x19] = (undefined8)(0);
      puVar7[0x18] = (undefined8)(0);
      *(undefined8 *)((long)puVar7 + 0xd4) = 0;
      *(undefined8 *)((long)puVar7 + 0xcc) = 0;
      pvVar9 = malloc(0x2364);
      *(void **)(((unsigned char *)self) + 0xd8) = pvVar9;
      memset(pvVar9,0,0x2364);
      FUN_0043db64(auStack_158);
      lVar14 = (decltype(lVar14))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xc0),auStack_158,0);
      FUN_0043db64(auStack_158);
      lVar18 = (decltype(lVar18))fine_lib_Lib_FileManager_loadBinary(*(undefined8 *)(((unsigned char *)self) + 0xd8),auStack_158,0);
      if ((lVar14 != 0) && (lVar18 != 0)) {
        *(unsigned char *)((char *)((unsigned char *)self) + 0xe9) = 0x1;
      }
      if (*(void **)(((unsigned char *)self) + 0xe0) != (void *)0x0) {
        lift_delete(*(void **)(((unsigned char *)self) + 0xe0));
      }
      pvVar9 = calloc(1,0x594);
      *(void **)(((unsigned char *)self) + 0xe0) = pvVar9;
      fine_lib_Lib_FileManager_loadBinary(pvVar9,"VP_SYSTEMDATA",0);
    }
  }
switchD_0043de78_caseD_3:
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCloud_Action(0x33ddf0UL, (void *)static_cast<void (*)(CMenuCloud *)>(&CMenuCloud_Action));
