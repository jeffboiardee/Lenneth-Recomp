#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x418960

/* TitleScene_update() */

void __thiscall TitleScene_update(TitleScene *self)

{
  void *pvVar1;
  long lVar2;
  size_t sVar3;
  undefined *puVar4;
  int iVar5;
  long *plVar6;
  FieldScene *this_00;
  WldMapScene *this_01;
  void *pvVar7;
  void *pvVar8;
  Lib_TaskManager *pLVar9;
  ulong uVar10;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
  if (*(int *)(((unsigned char *)self) + 0x20) == 1) {
    if ((*(unsigned char **)&PTR_s_instance_00bc0fd0)[0x18] == '\0') {
      Title_CValkyrieTitleApp_newExec();
      plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
      if ((char)plVar6[1] != '\0') {
        if (plVar6 != (long *)0x0) {
          lift_icall((void *)(*plVar6 + 8), (void *)plVar6);
        }
        *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
      }
      if (puVar4[0x18] == '\0') {
        return;
      }
    }
    puVar4[0x18] = 0;
    if (*(int *)(puVar4 + 0x1c) == 3) {
      TitleScene_localExit(self);
      pLVar9 = (Lib_TaskManager *)(*(Lib_TaskManager **)(((unsigned char *)self) + 8));
      this_01 = (WldMapScene *)(lift_new(0x40));
                    /* try { // try from 00418af0 to 00418af3 has its CatchHandler @ 00418bf8 */
      WldMapScene_WldMapScene(this_01);
      fine_lib_Lib_TaskManager_addScene(pLVar9,3,(TaskObject *)this_01);
      lVar2 = *(long *)(((unsigned char *)self) + 8);
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x20), self);
      pvVar7 = *(void **)(lVar2 + 8);
      pvVar8 = *(void **)(lVar2 + 0x10);
      if (pvVar8 != pvVar7) {
        uVar10 = 0;
        do {
          if (*(TitleScene **)((long)pvVar7 + uVar10 * 8) == self) {
            if (self != (TitleScene *)0x0) {
              lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
              pvVar7 = *(void **)(lVar2 + 8);
              pvVar8 = *(void **)(lVar2 + 0x10);
            }
            pvVar1 = (void *)((long)pvVar7 + uVar10 * 8);
            sVar3 = (long)pvVar8 - ((long)pvVar1 + 8);
            if (sVar3 != 0) {
              memmove(pvVar1,(void *)((long)pvVar1 + 8),sVar3);
            }
            pvVar7 = *(void **)(lVar2 + 8);
            self = (TitleScene *)0x0;
            pvVar8 = (void *)((long)pvVar1 + ((long)sVar3 >> 3) * 8);
            *(void **)(lVar2 + 0x10) = pvVar8;
          }
          uVar10 = uVar10 + 1;
        } while (uVar10 < (ulong)((long)pvVar8 - (long)pvVar7 >> 3));
      }
    }
    else if (*(int *)(puVar4 + 0x1c) == 2) {
      TitleScene_localExit(self);
      pLVar9 = (Lib_TaskManager *)(*(Lib_TaskManager **)(((unsigned char *)self) + 8));
      this_00 = (FieldScene *)(lift_new(0x58));
                    /* try { // try from 00418a34 to 00418a37 has its CatchHandler @ 00418bfc */
      FieldScene_FieldScene(this_00);
      fine_lib_Lib_TaskManager_addScene(pLVar9,2,(TaskObject *)this_00);
      lVar2 = *(long *)(((unsigned char *)self) + 8);
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x20), self);
      pvVar7 = *(void **)(lVar2 + 8);
      pvVar8 = *(void **)(lVar2 + 0x10);
      if (pvVar8 != pvVar7) {
        uVar10 = 0;
        do {
          if (*(TitleScene **)((long)pvVar7 + uVar10 * 8) == self) {
            if (self != (TitleScene *)0x0) {
              lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
              pvVar7 = *(void **)(lVar2 + 8);
              pvVar8 = *(void **)(lVar2 + 0x10);
            }
            pvVar1 = (void *)((long)pvVar7 + uVar10 * 8);
            sVar3 = (long)pvVar8 - ((long)pvVar1 + 8);
            if (sVar3 != 0) {
              memmove(pvVar1,(void *)((long)pvVar1 + 8),sVar3);
            }
            pvVar7 = *(void **)(lVar2 + 8);
            self = (TitleScene *)0x0;
            pvVar8 = (void *)((long)pvVar1 + ((long)sVar3 >> 3) * 8);
            *(void **)(lVar2 + 0x10) = pvVar8;
          }
          uVar10 = uVar10 + 1;
        } while (uVar10 < (ulong)((long)pvVar8 - (long)pvVar7 >> 3));
      }
    }
  }
  else if (*(int *)(((unsigned char *)self) + 0x20) == 0) {
    *(undefined4 *)(((unsigned char *)self) + 0x20) = 1;
    Title_CValkyrieTitleApp_titleInit(*(CValkyrieTitleApp **)(((unsigned char *)self) + 0x18));
    if (((*(unsigned char *)lift_load(&PTR_singleton_00bc3b70, 0, 8) & 1) == 0) &&
       (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3b70, 0, 8)), puVar4 = (decltype(puVar4))lift_load(&PTR_singleton_00bc59b8, 0, 8),
       iVar5 != 0)) {
      memset((*(unsigned char **)&PTR_singleton_00bc59b8) + 8,0,0x420);
      lift_cxa_atexit(lift_load(&PTR__Lib_GameCenterManager_00bc3408, 0, 8),puVar4,&PTR_LOOP_00b784e0);
      __cxa_guard_release(lift_load(&PTR_singleton_00bc3b70, 0, 8));
    }
    fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList((Lib_GameCenterManager *)lift_load(&PTR_singleton_00bc59b8, 0, 8));
    return;
  }
  return;
}


static lift_fn_register lift_reg_TitleScene_update(0x318960UL, (void *)static_cast<void (*)(TitleScene *)>(&TitleScene_update));
