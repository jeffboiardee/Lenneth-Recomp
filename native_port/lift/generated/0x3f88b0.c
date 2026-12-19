#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// exePurchaseProc @ 0x3f88b0

/* fine_lib_Lib_PurchaseManager_exePurchaseProc(int) */

undefined8 __thiscall
fine_lib_Lib_PurchaseManager_exePurchaseProc(Lib_PurchaseManager *self,int param_1)

{
  undefined1 *puVar1;
  byte bVar2;
  char cVar3;
  unsigned char LVar4;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  undefined8 uVar8;
  long lVar9;
  ulong uVar10;
  undefined4 uVar11;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc5eb8, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_singleton_00bc0430, 0, 8);
  uVar8 = 0;
  switch(*(undefined4 *)(((unsigned char *)self) + 8)) {
  case 0:
    *(undefined4 *)self = 0;
    if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8bbc to 003f8bc7 has its CatchHandler @ 003f9240 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      if (param_1 == 3) goto LAB_003f8914;
LAB_003f8bf8:
      fine_lib_AndroidStoreManager_initPurchase((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
    }
    else {
      if (param_1 != 3) goto LAB_003f8bf8;
LAB_003f8914:
      fine_lib_AndroidStoreManager_initRestore((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8),(void *)(((unsigned char *)self) + 0x28));
    }
    uVar11 = 1;
    break;
  case 1:
    if (((PTR_singleton_00bc0430 & 1) == 0) &&
       (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8b6c to 003f8b77 has its CatchHandler @ 003f9244 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      cVar3 = *puVar6;
    }
    else {
      cVar3 = *puVar6;
    }
    if (cVar3 != '\0') {
      return 0;
    }
    if (param_1 == 4) {
      uVar11 = 10;
    }
    else if (param_1 == 3) {
      uVar11 = 9;
    }
    else {
      if (param_1 != 1) goto LAB_003f8a78;
      uVar11 = 2;
    }
    break;
  case 2:
    if (((PTR_singleton_00bc0430 & 1) == 0) &&
       (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8c6c to 003f8c77 has its CatchHandler @ 003f9238 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    fine_lib_AndroidStoreManager_purchase((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8),(void *)(((unsigned char *)self) + 0x28),
               (void *)(((unsigned char *)self) + 0x10));
    uVar11 = 3;
    break;
  case 3:
    if (((PTR_singleton_00bc0430 & 1) == 0) &&
       (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8cb4 to 003f8cbf has its CatchHandler @ 003f9234 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      cVar3 = *puVar6;
    }
    else {
      cVar3 = *puVar6;
    }
    if (cVar3 != '\0') {
      return 0;
    }
    if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8ef8 to 003f8f03 has its CatchHandler @ 003f9220 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      cVar3 = puVar6[1];
    }
    else {
      cVar3 = puVar6[1];
    }
    if (cVar3 == '\0') {
      *(undefined4 *)self = 3;
      *(undefined4 *)(((unsigned char *)self) + 8) = 0xb;
      if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0))
      {
                    /* try { // try from 003f9134 to 003f913f has its CatchHandler @ 003f9204 */
        fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
        lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      }
      puVar6[2] = 0;
      if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0))
      {
                    /* try { // try from 003f917c to 003f9187 has its CatchHandler @ 003f9200 */
        fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
        lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      }
      fine_lib_AndroidStoreManager_systemExit((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      return 0;
    }
    if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8fc4 to 003f8fcf has its CatchHandler @ 003f9218 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      if ((*puVar5 & 1) != 0) goto LAB_003f8d10;
LAB_003f9000:
      iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8));
      if (iVar7 == 0) goto LAB_003f8d10;
                    /* try { // try from 003f9010 to 003f901b has its CatchHandler @ 003f9214 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      bVar2 = *puVar5;
    }
    else {
      if ((*puVar5 & 1) == 0) goto LAB_003f9000;
LAB_003f8d10:
      bVar2 = *puVar5;
    }
    if (((bVar2 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f905c to 003f9067 has its CatchHandler @ 003f9210 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    fine_lib_AndroidStoreManager_analysisPuchaseData((void *)puVar6,(void *)(puVar6 + 8),(int)(intptr_t)puVar6 + 0x20);
    if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f90a4 to 003f90af has its CatchHandler @ 003f920c */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    puVar6[1] = 0;
    *(undefined4 *)(((unsigned char *)self) + 8) = 0;
    ((unsigned char *)self)[4] = (unsigned char)0x0;
    *(undefined4 *)self = 2;
    goto LAB_003f89fc;
  case 4:
    if (((PTR_singleton_00bc0430 & 1) == 0) &&
       (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8d5c to 003f8d67 has its CatchHandler @ 003f9230 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    fine_lib_AndroidStoreManager_systemExit((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
    LVar4 = ((unsigned char *)self)[4];
    ((unsigned char *)self)[4] = (unsigned char)((char)LVar4 + 1U);
    if ((byte)((char)LVar4 + 1U) < 3) {
      *(undefined4 *)(((unsigned char *)self) + 8) = 0;
      return 0;
    }
LAB_003f8a78:
    *(undefined4 *)self = 3;
    *(undefined4 *)(((unsigned char *)self) + 8) = 0xb;
    return 0;
  default:
    goto switchD_003f88fc_caseD_5;
  case 8:
    if (((PTR_singleton_00bc0430 & 1) == 0) &&
       (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8b1c to 003f8b27 has its CatchHandler @ 003f9248 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      cVar3 = *puVar6;
    }
    else {
      cVar3 = *puVar6;
    }
    if (cVar3 == '\0') {
      if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0))
      {
                    /* try { // try from 003f8da4 to 003f8daf has its CatchHandler @ 003f922c */
        fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
        lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      }
      puVar6[2] = 0;
      puVar1 = (undefined1 *)(puVar6 + 9);
      if ((puVar6[8] & 1) != 0) {
        puVar1 = (undefined1 *)(*(undefined1 **)(puVar6 + 0x18));
      }
      *(undefined2 *)puVar6 = 0;
      *puVar1 = 0;
      if ((puVar6[8] & 1) == 0) {
        puVar6[8] = 0;
      }
      else {
        *(undefined8 *)(puVar6 + 0x10) = 0;
      }
      puVar1 = (undefined1 *)(puVar6 + 0x21);
      if ((puVar6[0x20] & 1) != 0) {
        puVar1 = (undefined1 *)(*(undefined1 **)(puVar6 + 0x30));
      }
      *puVar1 = 0;
      if ((puVar6[0x20] & 1) == 0) {
        puVar6[0x20] = 0;
      }
      else {
        *(undefined8 *)(puVar6 + 0x28) = 0;
      }
      *(undefined8 *)(puVar6 + 0x68) = 0;
      puVar1 = (undefined1 *)(puVar6 + 0x51);
      if ((puVar6[0x50] & 1) != 0) {
        puVar1 = (undefined1 *)(*(undefined1 **)(puVar6 + 0x60));
      }
      *(undefined4 *)(puVar6 + 0x70) = 0;
      *puVar1 = 0;
      if ((puVar6[0x50] & 1) == 0) {
        puVar6[0x50] = 0;
      }
      else {
        *(undefined8 *)(puVar6 + 0x58) = 0;
      }
      *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
    }
LAB_003f8e9c:
    uVar11 = 0xb;
    break;
  case 9:
    if (((PTR_singleton_00bc0430 & 1) == 0) &&
       (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8c1c to 003f8c27 has its CatchHandler @ 003f923c */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      cVar3 = *puVar6;
    }
    else {
      cVar3 = *puVar6;
    }
    if (cVar3 != '\0') {
      return 0;
    }
    if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8dec to 003f8df7 has its CatchHandler @ 003f9228 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    cVar3 = puVar6[1];
    if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8e34 to 003f8e3f has its CatchHandler @ 003f9224 */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    if (cVar3 == '\0') {
      if (puVar6[2] == '\0') {
        lVar9 = (decltype(lVar9))fine_lib_Lib_ConnectProt_getInstance();
        if ((*(byte *)(lVar9 + 8) & 1) == 0) {
          uVar10 = (decltype(uVar10))fine_lib_Lib_DeviceSystem_isNetworkConnect((char *)(lVar9 + 9));
        }
        else {
          uVar10 = (decltype(uVar10))fine_lib_Lib_DeviceSystem_isNetworkConnect(*(char **)(lVar9 + 0x18));
        }
        if ((uVar10 & 1) == 0) goto LAB_003f8e74;
      }
      else {
LAB_003f8e74:
        *(undefined4 *)self = 3;
        if (((*puVar5 & 1) == 0) &&
           (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f91c4 to 003f91cf has its CatchHandler @ 003f91fc */
          fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
          lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
          __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
        }
        puVar6[2] = 0;
      }
      if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0))
      {
                    /* try { // try from 003f90ec to 003f90f7 has its CatchHandler @ 003f9208 */
        fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
        lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
      }
      fine_lib_AndroidStoreManager_systemExit((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      goto LAB_003f8e9c;
    }
    puVar6[1] = 0;
    *(undefined4 *)(((unsigned char *)self) + 8) = 0;
    *(undefined4 *)self = 2;
    ((unsigned char *)self)[4] = (unsigned char)0x0;
    if (((*puVar5 & 1) == 0) && (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc0430, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003f8f7c to 003f8f87 has its CatchHandler @ 003f921c */
      fine_lib_AndroidStoreManager_AndroidStoreManager((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
      lift_cxa_atexit(lift_load(&PTR__AndroidStoreManager_00bc5338, 0, 8),lift_load(&PTR_singleton_00bc5eb8, 0, 8),&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc0430, 0, 8));
    }
    fine_lib_AndroidStoreManager_systemExit((AndroidStoreManager *)lift_load(&PTR_singleton_00bc5eb8, 0, 8));
    goto LAB_003f89fc;
  case 0xb:
    *(undefined4 *)(((unsigned char *)self) + 8) = 0;
    ((unsigned char *)self)[4] = (unsigned char)0x0;
LAB_003f89fc:
    uVar8 = 1;
    goto switchD_003f88fc_caseD_5;
  }
  uVar8 = 0;
  *(undefined4 *)(((unsigned char *)self) + 8) = uVar11;
switchD_003f88fc_caseD_5:
  return uVar8;
}


static lift_fn_register lift_reg_fine_lib_Lib_PurchaseManager_exePurchaseProc(0x2f88b0UL, (void *)static_cast<undefined8 (*)(Lib_PurchaseManager *, int)>(&fine_lib_Lib_PurchaseManager_exePurchaseProc));
