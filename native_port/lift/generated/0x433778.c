#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// shoppingMode @ 0x433778

/* CMenuDLCProp_shoppingMode() */

undefined8 __thiscall CMenuDLCProp_shoppingMode(CMenuDLCProp *self)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  uint uVar5;
  CommonDialog *pCVar6;
  ulong uVar7;
  undefined8 uVar8;
  int *piVar9;
  int iVar10;
  CSSBPManager *pCVar11;
  CVPDataBase *pCVar12;
  int *piVar13;
  undefined8 *puVar14;
  long lVar15;
  long lVar16;
  ulong uVar17;
  int iVar18;
  undefined *puVar19;
  
  puVar19 = (decltype(puVar19))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  if (((unsigned char *)self)[0x1d9] == (unsigned char)0x0) {
    pCVar6 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
    puVar14 = (undefined8 *)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
    if (pCVar6 == (CommonDialog *)0x0) {
      piVar9 = (int *)(*(int **)(((unsigned char *)self) + 0x1d0));
      if (piVar9 != (int *)0x0) {
        uVar5 = piVar9[0x1d];
        if ((int)uVar5 < 1) {
          iVar4 = 0;
          bVar1 = false;
        }
        else {
          uVar17 = 0;
          bVar1 = false;
          iVar4 = 0;
          iVar18 = 0;
          do {
            pCVar12 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
            iVar10 = piVar9[uVar17 + 0x1e];
            if (pCVar12 == (CVPDataBase *)0x0) {
              pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0043390c to 0043390f has its CatchHandler @ 00433f70 */
              CVPDataBase_CVPDataBase(pCVar12);
              *(CVPDataBase **)puVar3 = pCVar12;
            }
            uVar7 = (decltype(uVar7))CVPDataBase_IsDLCBuy(pCVar12,iVar10);
            if ((uVar7 & 1) != 0) {
              piVar9 = (int *)(*(int **)(((unsigned char *)self) + 0x1d0));
              iVar18 = iVar18 + 1;
              bVar1 = true;
              if (piVar9[0x1d] == iVar18) {
                iVar4 = 2;
                break;
              }
              iVar4 = 3;
            }
            piVar9 = (int *)(*(int **)(((unsigned char *)self) + 0x1d0));
            uVar17 = uVar17 + 1;
          } while (uVar5 != uVar17);
        }
        puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
        iVar18 = *piVar9;
        lVar16 = 0;
        puVar19 = (*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + 0x78;
        do {
          piVar13 = (int *)(puVar2 + lVar16 * 0x98 + 0x74);
          iVar10 = *piVar13;
          if (0 < iVar10) {
            lVar15 = 0;
            do {
              if (*(int *)(puVar19 + lVar15 * 4) == iVar18) {
                pCVar12 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
                if (pCVar12 == (CVPDataBase *)0x0) {
                  pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00433af0 to 00433af3 has its CatchHandler @ 00433f7c */
                  CVPDataBase_CVPDataBase(pCVar12);
                  *(CVPDataBase **)puVar3 = pCVar12;
                }
                uVar17 = (decltype(uVar17))CVPDataBase_IsDLCBuy(pCVar12,*(int *)(puVar2 + lVar16 * 0x98));
                if ((uVar17 & 1) != 0) {
                  iVar4 = 1;
                  bVar1 = true;
                  break;
                }
                iVar10 = *piVar13;
              }
              lVar15 = lVar15 + 1;
            } while (lVar15 < iVar10);
            piVar9 = (int *)(*(int **)(((unsigned char *)self) + 0x1d0));
          }
          puVar14 = (undefined8 *)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
          iVar18 = *piVar9;
          lVar16 = lVar16 + 1;
          puVar19 = (undefined *)(puVar19 + 0x98);
        } while (lVar16 != 10);
        if (iVar18 == 8) {
          if (*(long *)puVar3 == 0) {
            pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00433b7c to 00433b7f has its CatchHandler @ 00433f50 */
            CVPDataBase_CVPDataBase(pCVar12);
            *(CVPDataBase **)puVar3 = pCVar12;
          }
          uVar5 = (decltype(uVar5))CVPDataBase_IsDLCVoiceAndMovieCollectionAvailableForPurchase();
LAB_00433bb4:
          if ((uVar5 & 1) == 0) {
            iVar4 = 4;
          }
          if (!bVar1 && ((uVar5 ^ 0xffffffff) & 1) == 0) {
LAB_00433c58:
            *(unsigned char *)((char *)((unsigned char *)self) + 0x1d9) = 0x1;
            pCVar6 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
            if (pCVar6 == (CommonDialog *)0x0) {
              return 0;
            }
            goto LAB_00433da8;
          }
        }
        else {
          if (iVar18 == 9) {
            if (*(long *)puVar3 == 0) {
              pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00433ba4 to 00433ba7 has its CatchHandler @ 00433f4c */
              CVPDataBase_CVPDataBase(pCVar12);
              *(CVPDataBase **)puVar3 = pCVar12;
            }
            uVar5 = (decltype(uVar5))CVPDataBase_IsDLCVoiceCollectionAvailableForPurchase();
            goto LAB_00433bb4;
          }
          if (iVar18 == 10) {
            if (*(long *)puVar3 == 0) {
              pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00433b48 to 00433b4b has its CatchHandler @ 00433f54 */
              CVPDataBase_CVPDataBase(pCVar12);
              *(CVPDataBase **)puVar3 = pCVar12;
            }
            uVar5 = (decltype(uVar5))CVPDataBase_IsDLCMovieCollectionAvailableForPurchase();
            goto LAB_00433bb4;
          }
          if (!bVar1) goto LAB_00433c58;
        }
        pCVar6 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 00433be4 to 00433c13 has its CatchHandler @ 00433f60 */
        CommonDialog_CommonDialog(pCVar6,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,11000,false,
                   (CommonDialogTextDispBase *)0x0,0);
        *(CommonDialog **)(((unsigned char *)self) + 200) = pCVar6;
        if (iVar4 == 1) {
          CommonDialog_createLittleLine1OkButtonLong(pCVar6,*(char **)lift_load(&PTR_strDLCSetPurchasedTbl_00bc56b0, 0, 8),1);
        }
        else if (iVar4 == 2) {
          CommonDialog_createLittleLine2OkButton(pCVar6,*(char **)lift_load(&PTR_strDLCPurchasedTbl_00bc4df0, 0, 8),
                     *(char **)((*(unsigned char **)&PTR_strDLCPurchasedTbl_00bc4df0) + 8),1);
        }
        else if (iVar4 == 4) {
          CommonDialog_createLittleLine3OkButton(pCVar6,*(char **)lift_load(&PTR_strDLC100PerfectATbl_00bc0860, 0, 8),
                     *(char **)((*(unsigned char **)&PTR_strDLC100PerfectATbl_00bc0860) + 8),
                     *(char **)((*(unsigned char **)&PTR_strDLC100PerfectATbl_00bc0860) + 0x10),1);
        }
        else {
          CommonDialog_createLittleLine2YesNoButton(pCVar6,*(char **)lift_load(&PTR_strDLCShoppingDoublyTbl_00bc4730, 0, 8),
                     *(char **)((*(unsigned char **)&PTR_strDLCShoppingDoublyTbl_00bc4730) + 8),0,1);
        }
        CommonDialog_open(*(CommonDialog **)(((unsigned char *)self) + 200),10);
        pCVar11 = (CSSBPManager *)*puVar14;
        if (pCVar11 == (CSSBPManager *)0x0) {
          pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00433ce0 to 00433ce3 has its CatchHandler @ 00433f58 */
          CSSBPManager_CSSBPManager(pCVar11);
          *puVar14 = (undefined8)(pCVar11);
        }
        ((unsigned char *)pCVar11)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x1;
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
      }
      pCVar6 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
      if (pCVar6 == (CommonDialog *)0x0) {
        return 0;
      }
    }
LAB_00433da8:
    iVar4 = CommonDialog_update(pCVar6);
    if (iVar4 == 0) {
LAB_00433dbc:
      CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 200),10);
    }
    else if (iVar4 == 1) {
      *(undefined8 *)(((unsigned char *)self) + 0x1d0) = 0;
      goto LAB_00433dbc;
    }
    uVar17 = (decltype(uVar17))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 200));
    if ((uVar17 & 1) != 0) {
      pCVar6 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 200));
      if (pCVar6 != (CommonDialog *)0x0) {
        CommonDialog_dtor(pCVar6);
        lift_delete(pCVar6);
      }
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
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
      pCVar11 = (CSSBPManager *)*puVar14;
      if (pCVar11 == (CSSBPManager *)0x0) {
        pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00433eb8 to 00433ebb has its CatchHandler @ 00433f64 */
        CSSBPManager_CSSBPManager(pCVar11);
        *puVar14 = (undefined8)(pCVar11);
      }
      ((unsigned char *)pCVar11)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
      if (*(long *)(((unsigned char *)self) + 0x1d0) == 0) {
        *(undefined8 *)(((unsigned char *)self) + 0x1d0) = 0;
        goto LAB_00433a44;
      }
      *(unsigned char *)((char *)((unsigned char *)self) + 0x1d9) = 0x1;
      pCVar12 = (CVPDataBase *)(*(CVPDataBase **)puVar3);
      if (pCVar12 == (CVPDataBase *)0x0) {
        pCVar12 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00433f08 to 00433f0b has its CatchHandler @ 00433f5c */
        CVPDataBase_CVPDataBase(pCVar12);
        *(CVPDataBase **)puVar3 = pCVar12;
      }
      CVPDataBase_GoShopping((int)(intptr_t)pCVar12);
    }
LAB_00433f20:
    uVar8 = 0;
  }
  else {
    iVar4 = BuyDLCItem(**(int **)(((unsigned char *)self) + 0x1d0));
    if (iVar4 == -1) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x1d9) = 0x0;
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
      pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar19);
      if (pCVar11 == (CSSBPManager *)0x0) {
        pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 00433a18 to 00433a1b has its CatchHandler @ 00433f68 */
        CSSBPManager_CSSBPManager(pCVar11);
LAB_00433a1c:
        *(CSSBPManager **)puVar19 = pCVar11;
      }
    }
    else {
      if (iVar4 != 1) goto LAB_00433f20;
      CMenuDLCProp_updateItemList(self);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x1d9) = 0x0;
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
      pCVar11 = (CSSBPManager *)(*(CSSBPManager **)puVar19);
      if (pCVar11 == (CSSBPManager *)0x0) {
        pCVar11 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0043389c to 0043389f has its CatchHandler @ 00433f6c */
        CSSBPManager_CSSBPManager(pCVar11);
        goto LAB_00433a1c;
      }
    }
    ((unsigned char *)pCVar11)[(long)(*(int *)(((unsigned char *)self) + 0x60) % 0x20) * 0x14 + 0x71] = (unsigned char)0x0;
LAB_00433a44:
    uVar8 = 1;
  }
  return uVar8;
}


static lift_fn_register lift_reg_CMenuDLCProp_shoppingMode(0x333778UL, (void *)static_cast<undefined8 (*)(CMenuDLCProp *)>(&CMenuDLCProp_shoppingMode));
