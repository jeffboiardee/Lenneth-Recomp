#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0042b434(lift_string
                  *param_1,byte *param_2,char *param_3);
// ActionRecover @ 0x42accc

/* CDLCItemRecover_ActionRecover() */

void __thiscall CDLCItemRecover_ActionRecover(CDLCItemRecover *self)

{
  __ndk1 *this_00;
  long lVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  ulong uVar6;
  long lVar7;
  char *pcVar8;
  undefined **in_x2;
  int iVar9;
  undefined4 uVar10;
  int *piVar11;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_singleton_00bc5370, 0, 8);
  puVar2 = (decltype(puVar2))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  iVar5 = *(int *)(((unsigned char *)self) + 4);
  switch(iVar5) {
  case 0:
    *(undefined4 *)(((unsigned char *)self) + 0x30) = 0;
    lift_string_assign((lift_string *)
           (((unsigned char *)self) + 0x10),"",0);
    if (((PTR_singleton_00bc5370 & 1) == 0) &&
       (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5630, 0, 8),
       iVar5 != 0)) {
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
    fine_lib_Lib_PurchaseManager_init((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8));
    *(undefined4 *)(((unsigned char *)self) + 0xc) = 0;
    iVar5 = *(int *)(((unsigned char *)self) + 4) + 1;
    break;
  case 1:
    iVar5 = *(int *)(((unsigned char *)self) + 0xc);
    if (iVar5 < 10) {
      piVar11 = (int *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + (long)iVar5 * 0x98 + 0x54);
      do {
        iVar9 = iVar5;
        *(int *)(((unsigned char *)self) + 0xc) = iVar9;
        puVar4 = (decltype(puVar4))lift_load(&PTR_singleton_00bc5370, 0, 8);
        if (*piVar11 == 1) goto LAB_0042add0;
        piVar11 = (int *)(piVar11 + 0x26);
        iVar5 = iVar9 + 1;
      } while (iVar9 + 1 != 10);
      if (iVar9 < 10) {
LAB_0042add0:
        if (((PTR_singleton_00bc5370 & 1) == 0) &&
           (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc5630, 0, 8),
           iVar5 != 0)) {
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
        lift_string_basic_string(((lift_string *)frame_50),(void *)(puVar2 + (long)*(int *)(((unsigned char *)self) + 0xc) * 0x98 + 8));
        puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5630, 0, 8);
                    /* try { // try from 0042adf8 to 0042ae0b has its CatchHandler @ 0042b308 */
        fine_lib_Lib_PurchaseManager_setRestoreInit((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8),((lift_string *)frame_50));
        if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
          lift_delete((*((void **)((char *)frame_50 + 0x10))));
        }
        if (((*puVar4 & 1) == 0) &&
           (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar5 != 0)) {
          *(undefined4 *)puVar2 = 0;
          puVar2[4] = 0;
          *(undefined4 *)(puVar2 + 8) = 0;
          *(undefined8 *)(puVar2 + 0x98) = 0;
          *(undefined8 *)(puVar2 + 0x50) = 0;
          *(undefined8 *)(puVar2 + 0x18) = 0;
          *(undefined8 *)(puVar2 + 0x10) = 0;
          *(undefined8 *)(puVar2 + 0x28) = 0;
          *(undefined8 *)(puVar2 + 0x20) = 0;
          *(undefined8 *)(puVar2 + 0x38) = 0;
          *(undefined8 *)(puVar2 + 0x30) = 0;
          *(undefined8 *)(puVar2 + 0x48) = 0;
          *(undefined8 *)(puVar2 + 0x40) = 0;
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
        fine_lib_Lib_PurchaseManager_setRestoreInitChk((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8),*(int *)(((unsigned char *)self) + 0xc));
        iVar5 = *(int *)(((unsigned char *)self) + 4) + 1;
        break;
      }
    }
    iVar5 = 3;
    break;
  case 2:
    if (((PTR_singleton_00bc5370 & 1) == 0) &&
       (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5630, 0, 8),
       iVar5 != 0)) {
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
      in_x2 = (undefined **)&PTR_LOOP_00b784e0;
      lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8));
      __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
    }
    puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5630, 0, 8);
    uVar6 = (decltype(uVar6))fine_lib_Lib_PurchaseManager_exePurchaseProc((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8),3);
    if ((uVar6 & 1) != 0) {
      if (((*puVar4 & 1) == 0) && (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar5 != 0))
      {
        *(undefined4 *)puVar2 = 0;
        puVar2[4] = 0;
        *(undefined4 *)(puVar2 + 8) = 0;
        *(undefined8 *)(puVar2 + 0x98) = 0;
        *(undefined8 *)(puVar2 + 0x50) = 0;
        *(undefined8 *)(puVar2 + 0x18) = 0;
        *(undefined8 *)(puVar2 + 0x10) = 0;
        *(undefined8 *)(puVar2 + 0x28) = 0;
        *(undefined8 *)(puVar2 + 0x20) = 0;
        *(undefined8 *)(puVar2 + 0x38) = 0;
        *(undefined8 *)(puVar2 + 0x30) = 0;
        *(undefined8 *)(puVar2 + 0x48) = 0;
        *(undefined8 *)(puVar2 + 0x40) = 0;
        *(undefined8 *)(puVar2 + 0x68) = 0;
        *(undefined8 *)(puVar2 + 0x60) = 0;
        *(undefined8 *)(puVar2 + 0x78) = 0;
        *(undefined8 *)(puVar2 + 0x70) = 0;
        *(undefined8 *)(puVar2 + 0x88) = 0;
        *(undefined8 *)(puVar2 + 0x80) = 0;
        puVar2[0x90] = 0;
        in_x2 = (undefined **)&PTR_LOOP_00b784e0;
        lift_cxa_atexit(lift_load(&PTR__Lib_PurchaseManager_00bc1a88, 0, 8),puVar2);
        __cxa_guard_release(lift_load(&PTR_singleton_00bc5370, 0, 8));
      }
      puVar3 = (decltype(puVar3))lift_load(&PTR_ShopTblDLC_00bc00f8, 0, 8);
      if (*(int *)puVar2 - 1U < 2) {
        this_00 = (char *)(((unsigned char *)self) + 0x10);
        *(undefined4 *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + (long)*(int *)(((unsigned char *)self) + 0xc) * 0x98 + 0x50) = 1;
        std::operator+
                  (this_00,(void *)(puVar3 + (long)*(int *)(((unsigned char *)self) + 0xc) * 0x98 + 8),
                   (void *)in_x2);
        if ((((unsigned char *)self)[0x10] & 1) == 0) {
          *(undefined2 *)this_00 = 0;
        }
        else {
          **(undefined1 **)(((unsigned char *)self) + 0x20) = 0;
          *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
          if ((((unsigned char *)self)[0x10] & 1) != 0) {
            lift_delete(*(void **)(((unsigned char *)self) + 0x20));
            *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
          }
        }
        *(undefined8 *)(((unsigned char *)self) + 0x20) = local_58;
        *(undefined8 *)(((unsigned char *)self) + 0x18) = uStack_60;
        *(undefined8 *)this_00 = local_68;
        FUN_0042b434((lift_string
                  *)(&local_68), (byte *)(this_00), (char *)(","));
        if ((*(unsigned char *)this_00 & 1) == 0) {
          *(undefined2 *)this_00 = 0;
        }
        else {
          **(undefined1 **)(((unsigned char *)self) + 0x20) = 0;
          *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
          if ((((unsigned char *)self)[0x10] & 1) != 0) {
            lift_delete(*(void **)(((unsigned char *)self) + 0x20));
            *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
          }
        }
        *(undefined8 *)(((unsigned char *)self) + 0x20) = local_58;
        *(undefined8 *)(((unsigned char *)self) + 0x18) = uStack_60;
        *(undefined8 *)this_00 = local_68;
        iVar5 = *(int *)(((unsigned char *)self) + 0xc);
      }
      else {
        if (((*puVar4 & 1) == 0) &&
           (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), iVar5 != 0)) {
          *(undefined4 *)puVar2 = 0;
          puVar2[4] = 0;
          *(undefined4 *)(puVar2 + 8) = 0;
          *(undefined8 *)(puVar2 + 0x98) = 0;
          *(undefined8 *)(puVar2 + 0x50) = 0;
          *(undefined8 *)(puVar2 + 0x18) = 0;
          *(undefined8 *)(puVar2 + 0x10) = 0;
          *(undefined8 *)(puVar2 + 0x28) = 0;
          *(undefined8 *)(puVar2 + 0x20) = 0;
          *(undefined8 *)(puVar2 + 0x38) = 0;
          *(undefined8 *)(puVar2 + 0x30) = 0;
          *(undefined8 *)(puVar2 + 0x48) = 0;
          *(undefined8 *)(puVar2 + 0x40) = 0;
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
        if (*(int *)puVar2 == 3) {
          lVar7 = (decltype(lVar7))fine_lib_Lib_ConnectProt_getInstance();
          if ((*(byte *)(lVar7 + 8) & 1) == 0) {
            pcVar8 = (char *)(lVar7 + 9);
          }
          else {
            pcVar8 = (char *)(*(char **)(lVar7 + 0x18));
          }
          uVar6 = (decltype(uVar6))fine_lib_Lib_DeviceSystem_isNetworkConnect(pcVar8);
          uVar10 = 0xfffffffe;
          if ((uVar6 & 1) != 0) {
            uVar10 = 0xffffffff;
          }
          *(undefined4 *)(((unsigned char *)self) + 0x30) = uVar10;
          *(undefined4 *)(((unsigned char *)self) + 4) = 99;
          goto LAB_0042aef4;
        }
        iVar5 = *(int *)(((unsigned char *)self) + 0xc);
        if (iVar5 < 10) {
          *(undefined4 *)((*(unsigned char **)&PTR_ShopTblDLC_00bc00f8) + (long)iVar5 * 0x98 + 0x50) = 0;
          iVar5 = *(int *)(((unsigned char *)self) + 0xc);
        }
      }
      *(undefined4 *)(((unsigned char *)self) + 4) = 1;
      *(int *)(((unsigned char *)self) + 0xc) = iVar5 + 1;
    }
    goto LAB_0042aef4;
  case 3:
    iVar5 = 4;
    break;
  default:
    if (iVar5 != 99) {
      if (iVar5 == 100) {
        (*(unsigned char *)self) = (unsigned char)0x0;
        *(undefined4 *)(((unsigned char *)self) + 0x30) = 1;
      }
      goto LAB_0042aef4;
    }
    if (((PTR_singleton_00bc5370 & 1) == 0) &&
       (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc5370, 0, 8)), puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc5630, 0, 8),
       iVar5 != 0)) {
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
    fine_lib_Lib_PurchaseManager_release((Lib_PurchaseManager *)lift_load(&PTR_singleton_00bc5630, 0, 8));
  case 4:
    iVar5 = 100;
  }
  *(int *)(((unsigned char *)self) + 4) = iVar5;
LAB_0042aef4:
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CDLCItemRecover_ActionRecover(0x32acccUL, (void *)static_cast<void (*)(CDLCItemRecover *)>(&CDLCItemRecover_ActionRecover));
