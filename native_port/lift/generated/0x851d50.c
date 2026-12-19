#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// removeUpdateFromHash @ 0x851d50

/* lift_c_cocos2d_Scheduler_removeUpdateFromHash(cocos2d::_listEntry*) */

void __thiscall cocos2d_Scheduler_removeUpdateFromHash(Scheduler *self,_listEntry *param_1) LIFT_C_LABEL("cocos2d_Scheduler_removeUpdateFromHash");
/* lift_c_cocos2d_Scheduler_removeUpdateFromHash(cocos2d::_listEntry*) */

void __thiscall cocos2d_Scheduler_removeUpdateFromHash(Scheduler *self,_listEntry *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  long *plVar4;
  long *plVar5;
  undefined8 uVar6;
  code *pcVar7;
  Scheduler *pSVar8;
  long lVar9;
  undefined8 *puVar10;
  long lVar11;
  Scheduler *pSVar12;
  long *__ptr;
  void *pvVar13;
  
  pSVar12 = (Scheduler *)(((unsigned char *)self) + 0x28);
  if (*(long *)pSVar12 != 0) {
    plVar4 = (long *)(*(long **)(*(long *)((unsigned char *)pSVar12) + 0x50));
    uVar1 = ((uint)(byte)((unsigned char *)param_1)[0x43] * 0x1000000 - (*(int *)(((unsigned char *)param_1) + 0x44) + -0x61c88647)) +
            (uint)(byte)((unsigned char *)param_1)[0x42] * 0x10000 + (uint)(byte)((unsigned char *)param_1)[0x41] * 0x100 +
            (uint)(byte)((unsigned char *)param_1)[0x40] + 0x9f49bac2 ^ 0x7f76d;
    uVar2 = ((*(int *)(((unsigned char *)param_1) + 0x44) + -0x61c88647) - uVar1) + 0x1124109 ^ uVar1 << 8;
    uVar3 = 0xfeedbef7 - (uVar1 + uVar2) ^ uVar2 >> 0xd;
    uVar1 = (uVar1 - uVar2) - uVar3 ^ uVar3 >> 0xc;
    uVar2 = (uVar2 - uVar3) - uVar1 ^ uVar1 << 0x10;
    uVar3 = (uVar3 - uVar1) - uVar2 ^ uVar2 >> 5;
    uVar1 = (uVar1 - uVar2) - uVar3 ^ uVar3 >> 3;
    uVar2 = (uVar2 - uVar3) - uVar1 ^ uVar1 << 10;
    lVar9 = *(long *)(*plVar4 +
                     (ulong)(((uVar3 - uVar1) - uVar2 ^ uVar2 >> 0xf) & (int)(intptr_t)plVar4[1] - 1U) * 0x10)
    ;
    while (lVar9 != 0) {
      __ptr = (long *)(lVar9 - plVar4[4]);
      if (((int)__ptr[0x10] == 8) && (*(long *)__ptr[0xf] == *(long *)(((unsigned char *)param_1) + 0x40))) {
        plVar4 = (long *)__ptr[1];
        plVar5 = (long *)*plVar4;
        if (plVar5 == plVar4) {
          *(undefined8 *)*__ptr = 0;
          pvVar13 = (void *)__ptr[1];
        }
        else {
          if (plVar4 == *(long **)*__ptr) {
            *(long **)plVar4[1] = plVar5;
            puVar10 = (undefined8 *)*__ptr;
            uVar6 = *(undefined8 *)(__ptr[1] + 8);
          }
          else {
            plVar5[1] = plVar4[1];
            uVar6 = *(undefined8 *)__ptr[1];
            puVar10 = (undefined8 *)((undefined8 *)__ptr[1])[1];
            if (puVar10 == (undefined8 *)0x0) {
              puVar10 = (undefined8 *)(*(undefined8 **)*__ptr);
            }
          }
          *puVar10 = (undefined8)(uVar6);
          pvVar13 = (void *)__ptr[1];
        }
        if (pvVar13 == (void *)0x0) goto LAB_00851f28;
        plVar4 = (long *)(*(long **)((long)pvVar13 + 0x30));
        if ((long *)((long)pvVar13 + 0x10) == plVar4) {
          pcVar7 = (code *)(*(void **)(*plVar4 + 0x20));
LAB_00851f1c:
          lift_fcall((unsigned long)((unsigned long)pcVar7));
        }
        else if (plVar4 != (long *)0x0) {
          pcVar7 = (code *)(*(void **)(*plVar4 + 0x28));
          goto LAB_00851f1c;
        }
        lift_delete(pvVar13);
LAB_00851f28:
        lVar9 = __ptr[0xb];
        __ptr[1] = 0;
        if ((lVar9 == 0) && (__ptr[0xc] == 0)) {
          free((void *)**(undefined8 **)(*(long *)((unsigned char *)pSVar12) + 0x50));
          free(*(void **)(*(long *)((unsigned char *)pSVar12) + 0x50));
          *(long *)pSVar12 = 0;
        }
        else {
          lVar11 = *(long *)(*(long *)((unsigned char *)pSVar12) + 0x50);
          if (__ptr == (long *)(*(long *)(lVar11 + 0x18) - *(long *)(lVar11 + 0x20))) {
            *(long *)(lVar11 + 0x18) = *(long *)(lVar11 + 0x20) + lVar9;
            lVar9 = __ptr[0xb];
          }
          if (lVar9 == 0) {
            pSVar8 = (Scheduler *)(pSVar12);
          }
          else {
            pSVar8 = (Scheduler *)
                     (*(long *)(*(long *)(*(long *)((unsigned char *)pSVar12) + 0x50) + 0x20) + lVar9 + 0x10);
          }
          *(long *)pSVar8 = __ptr[0xc];
          if (__ptr[0xc] != 0) {
            *(long *)(*(long *)(*(long *)(*(long *)((unsigned char *)pSVar12) + 0x50) + 0x20) + __ptr[0xc] + 8) =
                 __ptr[0xb];
          }
          lVar11 = (ulong)((int)(*(long **)(*(long *)((unsigned char *)pSVar12) + 0x50))[1] - 1U &
                          *(uint *)((long)__ptr + 0x84)) * 0x10;
          lVar9 = **(long **)(*(long *)((unsigned char *)pSVar12) + 0x50) + lVar11;
          *(int *)(lVar9 + 8) = *(int *)(lVar9 + 8) + -1;
          plVar4 = (long *)(**(long **)(*(long *)((unsigned char *)pSVar12) + 0x50) + lVar11);
          if ((long *)*plVar4 == __ptr + 10) {
            *plVar4 = __ptr[0xe];
          }
          if (__ptr[0xd] != 0) {
            *(long *)(__ptr[0xd] + 0x20) = __ptr[0xe];
          }
          if (__ptr[0xe] != 0) {
            *(long *)(__ptr[0xe] + 0x18) = __ptr[0xd];
          }
          *(int *)(*(long *)(*(long *)((unsigned char *)pSVar12) + 0x50) + 0x10) =
               *(int *)(*(long *)(*(long *)((unsigned char *)pSVar12) + 0x50) + 0x10) + -1;
        }
        free(__ptr);
        return;
      }
      lVar9 = __ptr[0xe];
    }
  }
  return;
}


