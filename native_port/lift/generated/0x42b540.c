#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ActionBuy @ 0x42b540

/* CDLCItemRecover_ActionBuy() */

void __thiscall CDLCItemRecover_ActionBuy(CDLCItemRecover *self)

{
  long lVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  CommonDialog *pCVar5;
  ulong uVar6;
  long lVar7;
  StSaveData *this_00;
    alignas(8) unsigned char frame_78[0x18];
    alignas(8) unsigned char frame_60[0x18];
  long local_48;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5370, 0, 8);
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  iVar4 = *(int *)(((unsigned char *)self) + 8);
  if (999 < iVar4) {
    if ((CommonDialog *)lift_load(&DAT_00c23fb8, 0, 8) != (CommonDialog *)0x0) {
      *(uint32_t *)&DAT_00bcd0ec = (uint32_t)(CommonDialog_update(lift_load_arg(&DAT_00c23fb8)));
      iVar4 = *(int *)(((unsigned char *)self) + 8);
    }
    if (iVar4 < 0x5dc) {
      if (iVar4 == 1000) {
        if ((CommonDialog *)lift_load(&DAT_00c23fb8, 0, 8) == (CommonDialog *)0x0) {
          *(uint64_t *)&DAT_00c23fb8 = (uint64_t)((CommonDialog *)0x0);
        }
        pCVar5 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0042b8bc to 0042b8eb has its CatchHandler @ 0042bb5c */
        CommonDialog_CommonDialog(pCVar5,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                   (CommonDialogTextDispBase *)0x0,0);
        *(uint64_t *)&DAT_00c23fb8 = (uint64_t)pCVar5;
        CommonDialog_createRetryYesNoButton(pCVar5,*(char **)lift_load(&PTR_StrCMenuDLCConnectRetry_00bc2b58, 0, 8),
                   *(char **)((*(unsigned char **)&PTR_StrCMenuDLCConnectRetry_00bc2b58) + 8),
                   *(char **)((*(unsigned char **)&PTR_StrCMenuDLCConnectRetry_00bc2b58) + 0x10),0,1);
        CommonDialog_open(lift_load_arg(&DAT_00c23fb8),10);
        *(undefined4 *)(((unsigned char *)self) + 8) = 0x3f2;
      }
      else if (iVar4 == 0x3f2) {
        if (((*(int32_t *)&DAT_00bcd0ec) == 0) || ((*(int32_t *)&DAT_00bcd0ec) == 1)) {
          DAT_00c23fc0 = *(byte *)(*(int32_t *)&DAT_00bcd0ec);
          CommonDialog_close(lift_load_arg(&DAT_00c23fb8),10);
        }
        uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose((CommonDialogWindowBase *)lift_load(&DAT_00c23fb8, 0, 8));
        pCVar5 = (decltype(pCVar5))lift_load(&DAT_00c23fb8, 0, 8);
        if ((uVar6 & 1) != 0) {
          if ((CommonDialog *)lift_load(&DAT_00c23fb8, 0, 8) != (CommonDialog *)0x0) {
            CommonDialog_dtor(lift_load_arg(&DAT_00c23fb8));
            lift_delete(pCVar5);
          }
          *(uint64_t *)&DAT_00c23fb8 = (uint64_t)((CommonDialog *)0x0);
          *(uint32_t *)&DAT_00bcd0ec = (uint32_t)(0xffffffff);
          if ((DAT_00c23fc0 & 1) == 0) {
            *(uint *)(((unsigned char *)self) + 8) = -(~*(uint *)DAT_00c23fb0 & 1);
          }
          else {
            *(undefined4 *)(((unsigned char *)self) + 8) = 2000;
          }
        }
      }
      goto switchD_0042b5e4_default;
    }
    if (iVar4 == 0x5dc) {
      if ((CommonDialog *)lift_load(&DAT_00c23fb8, 0, 8) == (CommonDialog *)0x0) {
        *(uint64_t *)&DAT_00c23fb8 = (uint64_t)((CommonDialog *)0x0);
      }
      pCVar5 = (CommonDialog *)(lift_new(0x2f0));
                    /* try { // try from 0042b7d8 to 0042b807 has its CatchHandler @ 0042bb60 */
      CommonDialog_CommonDialog(pCVar5,*(Node **)lift_load(&PTR_s_game_layer_00bc4868, 0, 8),640.0,360.0,640.0,400.0,14000,false,
                 (CommonDialogTextDispBase *)0x0,0);
      *(uint64_t *)&DAT_00c23fb8 = (uint64_t)pCVar5;
      CommonDialog_createLittleLine1OkButton(pCVar5,*(char **)lift_load(&PTR_StrCMenuDLCConnectError_00bc56c0, 0, 8),1);
      CommonDialog_open(lift_load_arg(&DAT_00c23fb8),10);
      *(undefined4 *)(((unsigned char *)self) + 8) = 0x5e6;
      goto switchD_0042b5e4_default;
    }
    if (iVar4 == 0x5e6) {
      if ((*(int32_t *)&DAT_00bcd0ec) < 2) {
        DAT_00c23fc0 = 0;
        CommonDialog_close(lift_load_arg(&DAT_00c23fb8),10);
      }
      uVar6 = (decltype(uVar6))CommonDialogWindowBase_IsFullClose((CommonDialogWindowBase *)lift_load(&DAT_00c23fb8, 0, 8));
      pCVar5 = (decltype(pCVar5))lift_load(&DAT_00c23fb8, 0, 8);
      if ((uVar6 & 1) != 0) {
        if ((CommonDialog *)lift_load(&DAT_00c23fb8, 0, 8) != (CommonDialog *)0x0) {
          CommonDialog_dtor(lift_load_arg(&DAT_00c23fb8));
          lift_delete(pCVar5);
        }
        *(uint64_t *)&DAT_00c23fb8 = (uint64_t)((CommonDialog *)0x0);
        *(uint32_t *)&DAT_00bcd0ec = (uint32_t)(0xffffffff);
        *(undefined4 *)(((unsigned char *)self) + 8) = 2000;
      }
      goto switchD_0042b5e4_default;
    }
    if (iVar4 != 2000) goto switchD_0042b5e4_default;
LAB_0042b5b0:
    *(undefined4 *)(((unsigned char *)self) + 8) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x30) = 0xffffffff;
    goto switchD_0042b5e4_default;
  }
  switch(iVar4) {
  case 0:
    if (((PTR_singleton_00bc5370 & 1) == 0) &&
       (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5630, 0, 8),
       iVar4 != 0)) {
      *(undefined4 *)lift_load(&PTR_singleton_00bc5630, 0, 8) = 0;
      puVar2[4] = 0;
      *(undefined4 *)(puVar2 + 8) = 0;
      *(undefined8 *)(puVar2 + 0x98) = 0;
      *(undefined8 *)(puVar2 + 0x18) = 0;
      *(undefined8 *)(puVar2 + 0x10) = 0;
      *(undefined8 *)(puVar2 + 0x28) = 0;
      *(undefined8 *)(puVar2 + 0x20) = 0;
      *(undefined8 *)(puVar2 + 0x38) = 0;
      *(undefined8 *)(puVar2 + 0x30) = 0;
      *(undefined8 *)(puVar2 + 0x48) = 0;
      *(undefined8 *)(puVar2 + 0x40) = 0;
      *(undefined8 *)(puVar2 + 0x50) = 0;
      *(undefined8 *)(puVar2 + 0x68) = 0;
      *(undefined8 *)(puVar2 + 0x60) = 0;
      *(undefined8 *)(puVar2 + 0x78) = 0;
      *(undefined8 *)(puVar2 + 0x70) = 0;
      *(undefined8 *)(puVar2 + 0x88) = 0;
      *(undefined8 *)(puVar2 + 0x80) = 0;
      puVar2[0x90] = 0;
      lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar2,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
    }
    lift_string_basic_string(((lift_string *)frame_60),(void *)(*(long *)(((unsigned char *)self) + 0x28) + 8));
                    /* try { // try from 0042b608 to 0042b617 has its CatchHandler @ 0042bb9c */
    lift_string_lift_string(((lift_string *)frame_78),"");
                    /* try { // try from 0042b618 to 0042b62b has its CatchHandler @ 0042bb6c */
    fine_lib_Lib_PurchaseManager_setPurchaseInit((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8),((lift_string *)frame_60),((lift_string *)frame_78));
    if (((byte)((unsigned char *)frame_78)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_78 + 0x10))));
    }
    if (((byte)((unsigned char *)frame_60)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_60 + 0x10))));
    }
    goto LAB_0042b718;
  case 1:
    if (((PTR_singleton_00bc5370 & 1) == 0) &&
       (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc5630, 0, 8),
       iVar4 != 0)) {
      *(undefined4 *)lift_load(&PTR_singleton_00bc5630, 0, 8) = 0;
      puVar3[4] = 0;
      *(undefined4 *)(puVar3 + 8) = 0;
      *(undefined8 *)(puVar3 + 0x98) = 0;
      *(undefined8 *)(puVar3 + 0x18) = 0;
      *(undefined8 *)(puVar3 + 0x10) = 0;
      *(undefined8 *)(puVar3 + 0x28) = 0;
      *(undefined8 *)(puVar3 + 0x20) = 0;
      *(undefined8 *)(puVar3 + 0x38) = 0;
      *(undefined8 *)(puVar3 + 0x30) = 0;
      *(undefined8 *)(puVar3 + 0x48) = 0;
      *(undefined8 *)(puVar3 + 0x40) = 0;
      *(undefined8 *)(puVar3 + 0x50) = 0;
      *(undefined8 *)(puVar3 + 0x68) = 0;
      *(undefined8 *)(puVar3 + 0x60) = 0;
      *(undefined8 *)(puVar3 + 0x78) = 0;
      *(undefined8 *)(puVar3 + 0x70) = 0;
      *(undefined8 *)(puVar3 + 0x88) = 0;
      *(undefined8 *)(puVar3 + 0x80) = 0;
      puVar3[0x90] = 0;
      lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar3,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
    }
    puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc5630, 0, 8);
    uVar6 = (decltype(uVar6))fine_lib_Lib_PurchaseManager_exePurchaseProc((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8),1);
    if ((uVar6 & 1) == 0) break;
    if (((*puVar2 & 1) == 0) && (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar4 != 0)) {
      *(undefined4 *)puVar3 = 0;
      puVar3[4] = 0;
      *(undefined4 *)(puVar3 + 8) = 0;
      *(undefined8 *)(puVar3 + 0x98) = 0;
      *(undefined8 *)(puVar3 + 0x50) = 0;
      *(undefined8 *)(puVar3 + 0x18) = 0;
      *(undefined8 *)(puVar3 + 0x10) = 0;
      *(undefined8 *)(puVar3 + 0x28) = 0;
      *(undefined8 *)(puVar3 + 0x20) = 0;
      *(undefined8 *)(puVar3 + 0x38) = 0;
      *(undefined8 *)(puVar3 + 0x30) = 0;
      *(undefined8 *)(puVar3 + 0x48) = 0;
      *(undefined8 *)(puVar3 + 0x40) = 0;
      *(undefined8 *)(puVar3 + 0x68) = 0;
      *(undefined8 *)(puVar3 + 0x60) = 0;
      *(undefined8 *)(puVar3 + 0x78) = 0;
      *(undefined8 *)(puVar3 + 0x70) = 0;
      *(undefined8 *)(puVar3 + 0x88) = 0;
      *(undefined8 *)(puVar3 + 0x80) = 0;
      puVar3[0x90] = 0;
      lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar3,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
    }
    if (1 < *(int *)puVar3 - 1U) {
      lVar7 = (decltype(lVar7))fine_lib_Lib_ConnectProt_getInstance();
      if ((*(byte *)(lVar7 + 8) & 1) == 0) {
        uVar6 = (decltype(uVar6))fine_lib_Lib_DeviceSystem_isNetworkConnect((char *)(lVar7 + 9));
      }
      else {
        uVar6 = (decltype(uVar6))fine_lib_Lib_DeviceSystem_isNetworkConnect(*(char **)(lVar7 + 0x18));
      }
      if ((uVar6 & 1) != 0) {
        if (((*puVar2 & 1) == 0) &&
           (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar4 != 0)) {
          *(undefined4 *)puVar3 = 0;
          puVar3[4] = 0;
          *(undefined4 *)(puVar3 + 8) = 0;
          *(undefined8 *)(puVar3 + 0x98) = 0;
          *(undefined8 *)(puVar3 + 0x50) = 0;
          *(undefined8 *)(puVar3 + 0x18) = 0;
          *(undefined8 *)(puVar3 + 0x10) = 0;
          *(undefined8 *)(puVar3 + 0x28) = 0;
          *(undefined8 *)(puVar3 + 0x20) = 0;
          *(undefined8 *)(puVar3 + 0x38) = 0;
          *(undefined8 *)(puVar3 + 0x30) = 0;
          *(undefined8 *)(puVar3 + 0x48) = 0;
          *(undefined8 *)(puVar3 + 0x40) = 0;
          *(undefined8 *)(puVar3 + 0x68) = 0;
          *(undefined8 *)(puVar3 + 0x60) = 0;
          *(undefined8 *)(puVar3 + 0x78) = 0;
          *(undefined8 *)(puVar3 + 0x70) = 0;
          *(undefined8 *)(puVar3 + 0x88) = 0;
          *(undefined8 *)(puVar3 + 0x80) = 0;
          puVar3[0x90] = 0;
          lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar3,&PTR_LOOP_00b784e0);
          __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
        }
        if (*(int *)puVar3 != 4) goto LAB_0042b5b0;
      }
      DAT_00c23fb0 = 1;
      *(undefined4 *)(((unsigned char *)self) + 8) = 1000;
      break;
    }
LAB_0042b718:
    *(int *)(((unsigned char *)self) + 8) = *(int *)(((unsigned char *)self) + 8) + 1;
    break;
  case 2:
    *(undefined4 *)(((unsigned char *)self) + 8) = 3;
    break;
  case 3:
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) = 1;
    puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
    iVar4 = **(int **)(((unsigned char *)self) + 0x28);
    if (iVar4 - 1U < 10) {
      this_00 = (StSaveData *)(*(StSaveData **)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8));
      if (this_00 == (StSaveData *)0x0) {
        this_00 = (StSaveData *)(lift_new(0x594));
                    /* try { // try from 0042b764 to 0042b767 has its CatchHandler @ 0042bb58 */
        CVPSystemData_StSaveData_StSaveData(this_00);
        *(StSaveData **)puVar2 = this_00;
      }
      *(uint *)(((unsigned char *)this_00) + 0x1c) =
           *(uint *)(((unsigned char *)this_00) + 0x1c) |
           1 << (ulong)(*(uint *)(&DAT_009dd784 +
                                 *(long *)(&DAT_009dd7d8 + (long)(int)(iVar4 - 1U) * 8) * 8) & 0x1f)
      ;
      CVPSystemData_Save();
    }
    *(undefined4 *)(((unsigned char *)self) + 8) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x30) = 1;
  }
switchD_0042b5e4_default:
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CDLCItemRecover_ActionBuy(0x32b540UL, (void *)static_cast<void (*)(CDLCItemRecover *)>(&CDLCItemRecover_ActionBuy));
