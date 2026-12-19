#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x42a560

/* CDLCPriceGetter_Action() */

void __thiscall CDLCPriceGetter_Action(CDLCPriceGetter *self)

{
  long lVar1;
  char *pcVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  ulong uVar10;
  unsigned char CVar11;
  int *piVar12;
  CommonDialog *pCVar13;
    alignas(8) unsigned char frame_70[0x18];
  long local_58;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc5630, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_singleton_00bc5370, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  iVar9 = *(int *)(((unsigned char *)self) + 4);
  CVar11 = (unsigned char)0x0;
  if (99 < iVar9) {
    if (iVar9 == 100) {
      LIFT_DATA_PTR_BYTE(0xac5748) = 1;
      pCVar13 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0042a78c to 0042a7bf has its CatchHandler @ 0042acb8 */
      CommonDialog_CommonDialog(pCVar13,*(Node **)((*(unsigned char **)&PTR_s_game_layer_00bc4868) + 0x10),640.0,360.0,600.0,400.0,
                 0x70000000,false,(CommonDialogTextDispBase *)0x0,0);
      *(CommonDialog **)(((unsigned char *)self) + 0x10) = pCVar13;
      CommonDialog_createRetryYesNoButton(pCVar13,"Connection failed.",
                 "Please try again after checking your device\'s settings",
                 "and connection strength.",1,2);
      CVar11 = (unsigned char)0x0;
      ((unsigned char *)self)[9] = (unsigned char)0x0;
      *(undefined4 *)(((unsigned char *)self) + 4) = 0x6e;
      goto LAB_0042aab0;
    }
    if (iVar9 == 0x6e) {
      iVar9 = CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0x10));
      if (iVar9 == 2) {
        LIFT_DATA_PTR_BYTE(0xac5748) = 0;
        CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0x10),10);
        CVar11 = (unsigned char)0x0;
        *(undefined4 *)(((unsigned char *)self) + 4) = 0x78;
        *(undefined2 *)(((unsigned char *)self) + 9) = 0x100;
        goto LAB_0042aab0;
      }
      if (iVar9 == 1) {
        LIFT_DATA_PTR_BYTE(0xac5748) = 0;
        CommonDialog_close(*(CommonDialog **)(((unsigned char *)self) + 0x10),10);
        CVar11 = (unsigned char)0x0;
        *(undefined4 *)(((unsigned char *)self) + 4) = 0x78;
        ((unsigned char *)self)[9] = (unsigned char)0x1;
        goto LAB_0042aab0;
      }
    }
    else {
      if (iVar9 != 0x78) goto LAB_0042aab0;
      if (*(CommonDialog **)(((unsigned char *)self) + 0x10) == (CommonDialog *)0x0) {
        if (((unsigned char *)self)[9] != (unsigned char)0x0) {
          CVar11 = (unsigned char)0x0;
          *(undefined4 *)(((unsigned char *)self) + 4) = 0;
          goto LAB_0042aab0;
        }
        goto LAB_0042aaac;
      }
      CommonDialog_update(*(CommonDialog **)(((unsigned char *)self) + 0x10));
      uVar10 = (decltype(uVar10))CommonDialogWindowBase_IsFullClose(*(CommonDialogWindowBase **)(((unsigned char *)self) + 0x10));
      if ((uVar10 & 1) != 0) {
        pCVar13 = (CommonDialog *)(*(CommonDialog **)(((unsigned char *)self) + 0x10));
        if (pCVar13 != (CommonDialog *)0x0) {
          CommonDialog_dtor(pCVar13);
          lift_delete(pCVar13);
        }
        CVar11 = (unsigned char)0x0;
        *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
        goto LAB_0042aab0;
      }
    }
LAB_0042a88c:
    CVar11 = (unsigned char)0x0;
    goto LAB_0042aab0;
  }
  if (iVar9 == 0) {
    ((unsigned char *)self)[10] = (unsigned char)0x0;
    ((unsigned char *)self)[8] = (unsigned char)0x0;
    if (((*puVar5 & 1) == 0) && (iVar9 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar9 != 0)) {
      *(undefined4 *)puVar6 = 0;
      puVar6[4] = 0;
      *(undefined4 *)(puVar6 + 8) = 0;
      *(undefined8 *)(puVar6 + 0x98) = 0;
      *(undefined8 *)(puVar6 + 0x50) = 0;
      *(undefined8 *)(puVar6 + 0x18) = 0;
      *(undefined8 *)(puVar6 + 0x10) = 0;
      *(undefined8 *)(puVar6 + 0x28) = 0;
      *(undefined8 *)(puVar6 + 0x20) = 0;
      *(undefined8 *)(puVar6 + 0x38) = 0;
      *(undefined8 *)(puVar6 + 0x30) = 0;
      *(undefined8 *)(puVar6 + 0x48) = 0;
      *(undefined8 *)(puVar6 + 0x40) = 0;
      *(undefined8 *)(puVar6 + 0x68) = 0;
      *(undefined8 *)(puVar6 + 0x60) = 0;
      *(undefined8 *)(puVar6 + 0x78) = 0;
      *(undefined8 *)(puVar6 + 0x70) = 0;
      *(undefined8 *)(puVar6 + 0x88) = 0;
      *(undefined8 *)(puVar6 + 0x80) = 0;
      puVar6[0x90] = 0;
      lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar6,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
    }
    fine_lib_Lib_PurchaseManager_init((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8));
    iVar9 = *(int *)(((unsigned char *)self) + 4);
    *(undefined4 *)self = 0;
  }
  else {
    if (iVar9 != 1) {
      if (iVar9 != 2) goto LAB_0042aab0;
      if (((PTR_singleton_00bc5370 & 1) == 0) &&
         (iVar9 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar9 != 0)) {
        *(undefined4 *)puVar6 = 0;
        puVar6[4] = 0;
        *(undefined4 *)(puVar6 + 8) = 0;
        *(undefined8 *)(puVar6 + 0x98) = 0;
        *(undefined8 *)(puVar6 + 0x50) = 0;
        *(undefined8 *)(puVar6 + 0x18) = 0;
        *(undefined8 *)(puVar6 + 0x10) = 0;
        *(undefined8 *)(puVar6 + 0x28) = 0;
        *(undefined8 *)(puVar6 + 0x20) = 0;
        *(undefined8 *)(puVar6 + 0x38) = 0;
        *(undefined8 *)(puVar6 + 0x30) = 0;
        *(undefined8 *)(puVar6 + 0x48) = 0;
        *(undefined8 *)(puVar6 + 0x40) = 0;
        *(undefined8 *)(puVar6 + 0x68) = 0;
        *(undefined8 *)(puVar6 + 0x60) = 0;
        *(undefined8 *)(puVar6 + 0x78) = 0;
        *(undefined8 *)(puVar6 + 0x70) = 0;
        *(undefined8 *)(puVar6 + 0x88) = 0;
        *(undefined8 *)(puVar6 + 0x80) = 0;
        puVar6[0x90] = 0;
        lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar6,&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
      }
      puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc5630, 0, 8);
      uVar10 = (decltype(uVar10))fine_lib_Lib_PurchaseManager_exePurchaseProc((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8),3);
      if ((uVar10 & 1) == 0) goto LAB_0042a88c;
      if (((*puVar5 & 1) == 0) && (iVar9 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar9 != 0))
      {
        *(undefined4 *)puVar6 = 0;
        puVar6[4] = 0;
        *(undefined4 *)(puVar6 + 8) = 0;
        *(undefined8 *)(puVar6 + 0x98) = 0;
        *(undefined8 *)(puVar6 + 0x50) = 0;
        *(undefined8 *)(puVar6 + 0x18) = 0;
        *(undefined8 *)(puVar6 + 0x10) = 0;
        *(undefined8 *)(puVar6 + 0x28) = 0;
        *(undefined8 *)(puVar6 + 0x20) = 0;
        *(undefined8 *)(puVar6 + 0x38) = 0;
        *(undefined8 *)(puVar6 + 0x30) = 0;
        *(undefined8 *)(puVar6 + 0x48) = 0;
        *(undefined8 *)(puVar6 + 0x40) = 0;
        *(undefined8 *)(puVar6 + 0x68) = 0;
        *(undefined8 *)(puVar6 + 0x60) = 0;
        *(undefined8 *)(puVar6 + 0x78) = 0;
        *(undefined8 *)(puVar6 + 0x70) = 0;
        *(undefined8 *)(puVar6 + 0x88) = 0;
        *(undefined8 *)(puVar6 + 0x80) = 0;
        puVar6[0x90] = 0;
        lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar6,&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
      }
      if (*(int *)puVar6 - 1U < 2) {
        *(undefined4 *)(puVar3 + (long)*(int *)self * 0x98 + 0x50) = 1;
      }
      lift_string_assign((lift_string *)
             (puVar3 + (long)*(int *)self * 0x98 + 0x58),"",0);
      puVar4 = (decltype(puVar4))lift_load(&PTR_singleton_00bc0430, 0, 8);
      if (((PTR_singleton_00bc0430 & 1) == 0) &&
         (iVar9 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar9 != 0)) {
                    /* try { // try from 0042ab54 to 0042ab5f has its CatchHandler @ 0042ac8c */
        fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
        lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      }
      puVar7 = (decltype(puVar7))lift_load(&PTR_singleton_00bc5eb8, 0, 8);
      if ((*(unsigned char **)&PTR_singleton_00bc5eb8)[2] == '\0') {
        if (((*puVar4 & 1) == 0) &&
           (iVar9 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar9 != 0)) {
                    /* try { // try from 0042ab9c to 0042aba7 has its CatchHandler @ 0042ac88 */
          fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
          lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
          __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
        }
        if ((lift_string *)
            (puVar3 + (long)*(int *)self * 0x98 + 0x58) !=
            (lift_string *)
            (puVar7 + 0x98)) {
          uVar10 = (ulong)((byte)puVar7[0x98] >> 1);
          pcVar2 = (char *)(puVar7 + 0x99);
          if ((puVar7[0x98] & 1) != 0) {
            uVar10 = *(ulong *)(puVar7 + 0xa0);
            pcVar2 = (char *)(*(char **)(puVar7 + 0xa8));
          }
          lift_string_assign((lift_string
                      *)(puVar3 + (long)*(int *)self * 0x98 + 0x58),pcVar2,uVar10);
        }
        if (((*puVar4 & 1) == 0) &&
           (iVar9 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar9 != 0)) {
                    /* try { // try from 0042abe4 to 0042abef has its CatchHandler @ 0042ac84 */
          fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
          lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
          __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
        }
        lift_string_assign((lift_string *)
                 (puVar7 + 0x98),"",0);
      }
      iVar9 = *(int *)self;
      if ((puVar3[(long)iVar9 * 0x98 + 0x58] & 1) == 0) {
        if ((byte)puVar3[(long)iVar9 * 0x98 + 0x58] >> 1 == 0) goto LAB_0042a948;
      }
      else if (*(long *)(puVar3 + (long)iVar9 * 0x98 + 0x60) == 0) {
LAB_0042a948:
        if (((*puVar5 & 1) == 0) &&
           (iVar9 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar9 != 0)) {
          *(undefined4 *)puVar6 = 0;
          puVar6[4] = 0;
          *(undefined4 *)(puVar6 + 8) = 0;
          *(undefined8 *)(puVar6 + 0x98) = 0;
          *(undefined8 *)(puVar6 + 0x50) = 0;
          *(undefined8 *)(puVar6 + 0x18) = 0;
          *(undefined8 *)(puVar6 + 0x10) = 0;
          *(undefined8 *)(puVar6 + 0x28) = 0;
          *(undefined8 *)(puVar6 + 0x20) = 0;
          *(undefined8 *)(puVar6 + 0x38) = 0;
          *(undefined8 *)(puVar6 + 0x30) = 0;
          *(undefined8 *)(puVar6 + 0x48) = 0;
          *(undefined8 *)(puVar6 + 0x40) = 0;
          *(undefined8 *)(puVar6 + 0x68) = 0;
          *(undefined8 *)(puVar6 + 0x60) = 0;
          *(undefined8 *)(puVar6 + 0x78) = 0;
          *(undefined8 *)(puVar6 + 0x70) = 0;
          *(undefined8 *)(puVar6 + 0x88) = 0;
          *(undefined8 *)(puVar6 + 0x80) = 0;
          puVar6[0x90] = 0;
          lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar6,&PTR_LOOP_00b784e0);
          __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
        }
        fine_lib_Lib_PurchaseManager_release((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8));
        CVar11 = (unsigned char)0x0;
        *(undefined4 *)(((unsigned char *)self) + 4) = 100;
        goto LAB_0042aab0;
      }
      CVar11 = (unsigned char)0x0;
      *(int *)self = iVar9 + 1;
      *(undefined4 *)(((unsigned char *)self) + 4) = 1;
      goto LAB_0042aab0;
    }
    iVar9 = *(int *)self;
    if (iVar9 < 10) {
      piVar12 = (int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + (long)iVar9 * 0x98 + 0x54);
      iVar8 = iVar9;
      do {
        iVar9 = iVar8;
        *(int *)self = iVar9;
        if (*piVar12 == 1) break;
        piVar12 = (int *)(piVar12 + 0x26);
        iVar8 = iVar9 + 1;
      } while (iVar9 + 1 != 10);
    }
    if (((*puVar5 & 1) == 0) && (iVar8 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar8 != 0)) {
      *(undefined4 *)puVar6 = 0;
      puVar6[4] = 0;
      *(undefined4 *)(puVar6 + 8) = 0;
      *(undefined8 *)(puVar6 + 0x98) = 0;
      *(undefined8 *)(puVar6 + 0x50) = 0;
      *(undefined8 *)(puVar6 + 0x18) = 0;
      *(undefined8 *)(puVar6 + 0x10) = 0;
      *(undefined8 *)(puVar6 + 0x28) = 0;
      *(undefined8 *)(puVar6 + 0x20) = 0;
      *(undefined8 *)(puVar6 + 0x38) = 0;
      *(undefined8 *)(puVar6 + 0x30) = 0;
      *(undefined8 *)(puVar6 + 0x48) = 0;
      *(undefined8 *)(puVar6 + 0x40) = 0;
      *(undefined8 *)(puVar6 + 0x68) = 0;
      *(undefined8 *)(puVar6 + 0x60) = 0;
      *(undefined8 *)(puVar6 + 0x78) = 0;
      *(undefined8 *)(puVar6 + 0x70) = 0;
      *(undefined8 *)(puVar6 + 0x88) = 0;
      *(undefined8 *)(puVar6 + 0x80) = 0;
      puVar6[0x90] = 0;
      lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar6,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
    }
    if (9 < iVar9) {
      fine_lib_Lib_PurchaseManager_release((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8));
      *(undefined4 *)(((unsigned char *)self) + 4) = 0;
LAB_0042aaac:
      CVar11 = (unsigned char)0x1;
      goto LAB_0042aab0;
    }
    lift_string_basic_string(((lift_string *)frame_70),(void *)(puVar3 + (long)*(int *)self * 0x98 + 8));
                    /* try { // try from 0042a8c0 to 0042a8cf has its CatchHandler @ 0042aca4 */
    fine_lib_Lib_PurchaseManager_setRestoreInit((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8),((lift_string *)frame_70));
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_70 + 0x10))));
    }
    iVar9 = *(int *)(((unsigned char *)self) + 4);
  }
  CVar11 = (unsigned char)0x0;
  *(int *)(((unsigned char *)self) + 4) = iVar9 + 1;
LAB_0042aab0:
  ((unsigned char *)self)[8] = CVar11;
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CDLCPriceGetter_Action(0x32a560UL, (void *)static_cast<void (*)(CDLCPriceGetter *)>(&CDLCPriceGetter_Action));
