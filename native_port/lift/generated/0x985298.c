#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00985298 @ 0x985298

void FUN_00985298(long *param_1) LIFT_C_LABEL("FUN_00985298");
void FUN_00985298(long *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  int iVar7;
  long lVar8;
  void *pvVar9;
  long lVar10;
  undefined8 *puVar11;
  int iVar12;
  int iVar13;
  long *plVar14;
  
  iVar7 = (int)param_1[0x38];
  if (iVar7 == 1) {
    lVar10 = param_1[0x39];
    iVar7 = 1;
    lVar8 = param_1[0x39];
    uVar2 = *(uint *)(lVar10 + 0xc);
    uVar1 = *(uint *)(lVar10 + 0x20);
    *(undefined4 *)(param_1 + 0x3d) = *(undefined4 *)(lVar10 + 0x1c);
    uVar4 = 0;
    if (uVar2 != 0) {
      uVar4 = uVar1 / uVar2;
    }
    *(uint *)((long)param_1 + 0x1ec) = uVar1;
    *(undefined4 *)(lVar10 + 0x38) = 1;
    *(undefined4 *)(lVar10 + 0x3c) = 1;
    *(undefined4 *)(lVar10 + 0x40) = 1;
    *(undefined4 *)(lVar10 + 0x44) = *(undefined4 *)(lVar10 + 0x24);
    *(undefined4 *)(lVar10 + 0x48) = 1;
    uVar1 = uVar1 - uVar4 * uVar2;
    if (uVar1 == 0) {
      uVar1 = uVar2;
    }
    *(uint *)(lVar10 + 0x4c) = uVar1;
    lVar10 = *(long *)(lVar8 + 0x50);
    *(undefined4 *)(param_1 + 0x3e) = 1;
    *(undefined4 *)((long)param_1 + 500) = 0;
  }
  else {
    if (3 < iVar7 - 1U) {
      lVar8 = *param_1;
      *(int *)(lVar8 + 0x2c) = iVar7;
      *(undefined4 *)(lVar8 + 0x28) = 0x1b;
      *(undefined4 *)(*param_1 + 0x30) = 4;
      lift_icall((void *)(*param_1), (void *)param_1);
    }
    uVar6 = (decltype(uVar6))jdiv_round_up((int)param_1[6],
                          (long)((int)param_1[0x34] * *(int *)((long)param_1 + 0x22c)));
    *(undefined4 *)(param_1 + 0x3d) = uVar6;
    uVar6 = (decltype(uVar6))jdiv_round_up(*(undefined4 *)((long)param_1 + 0x34),
                          (long)(*(int *)((long)param_1 + 0x1a4) * *(int *)((long)param_1 + 0x22c)))
    ;
    *(undefined4 *)(param_1 + 0x3e) = 0;
    iVar7 = (int)param_1[0x38];
    *(undefined4 *)((long)param_1 + 0x1ec) = uVar6;
    if (iVar7 < 1) goto LAB_0098550c;
    plVar14 = (long *)(param_1 + 0x39);
    iVar12 = 0;
    iVar13 = 0;
    while( true ) {
      lVar8 = *plVar14;
      uVar1 = *(uint *)(lVar8 + 8);
      uVar2 = *(uint *)(lVar8 + 0xc);
      uVar4 = 0;
      if (uVar1 != 0) {
        uVar4 = *(uint *)(lVar8 + 0x1c) / uVar1;
      }
      *(uint *)(lVar8 + 0x44) = uVar1 * *(int *)(lVar8 + 0x24);
      iVar3 = uVar1 * uVar2;
      *(uint *)(lVar8 + 0x38) = uVar1;
      *(uint *)(lVar8 + 0x3c) = uVar2;
      *(int *)(lVar8 + 0x40) = iVar3;
      uVar5 = 0;
      if (uVar2 != 0) {
        uVar5 = *(uint *)(lVar8 + 0x20) / uVar2;
      }
      uVar4 = *(uint *)(lVar8 + 0x1c) - uVar4 * uVar1;
      if (uVar4 == 0) {
        uVar4 = uVar1;
      }
      *(uint *)(lVar8 + 0x48) = uVar4;
      uVar1 = *(uint *)(lVar8 + 0x20) - uVar5 * uVar2;
      if (uVar1 == 0) {
        uVar1 = uVar2;
      }
      *(uint *)(lVar8 + 0x4c) = uVar1;
      if (10 < iVar3 + iVar12) {
        puVar11 = (undefined8 *)*param_1;
        *(undefined4 *)(puVar11 + 5) = 0xe;
        lift_fcall((unsigned long)(*puVar11), param_1);
        iVar7 = (int)param_1[0x38];
      }
      if (0 < iVar3) {
        iVar12 = (int)param_1[0x3e];
        *(int *)((long)param_1 + (long)iVar12 * 4 + 500) = iVar13;
        if (0 < iVar3 + -1) {
          *(int *)((long)param_1 + (long)(iVar12 + 1) * 4 + 500) = iVar13;
          if (2 < iVar3) {
            *(int *)((long)param_1 + (long)(iVar12 + 2) * 4 + 500) = iVar13;
            if (3 < iVar3) {
              *(int *)((long)param_1 + (long)(iVar12 + 3) * 4 + 500) = iVar13;
              if (4 < iVar3) {
                *(int *)((long)param_1 + (long)(iVar12 + 4) * 4 + 500) = iVar13;
                if (5 < iVar3) {
                  *(int *)((long)param_1 + (long)(iVar12 + 5) * 4 + 500) = iVar13;
                  if (6 < iVar3) {
                    *(int *)((long)param_1 + (long)(iVar12 + 6) * 4 + 500) = iVar13;
                    if (7 < iVar3) {
                      *(int *)((long)param_1 + (long)(iVar12 + 7) * 4 + 500) = iVar13;
                      if (8 < iVar3) {
                        *(int *)((long)param_1 + (long)(iVar12 + 8) * 4 + 500) = iVar13;
                        if (9 < iVar3) {
                          *(int *)((long)param_1 + (long)(iVar12 + 9) * 4 + 500) = iVar13;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        *(int *)(param_1 + 0x3e) = iVar3 + -1 + iVar12 + 1;
      }
      iVar13 = iVar13 + 1;
      plVar14 = (long *)(plVar14 + 1);
      if (iVar7 <= iVar13) break;
      iVar12 = (int)param_1[0x3e];
    }
    if (iVar7 < 1) goto LAB_0098550c;
    lVar8 = param_1[0x39];
    lVar10 = *(long *)(lVar8 + 0x50);
  }
  if (lVar10 == 0) {
    uVar1 = *(uint *)(lVar8 + 0x10);
    if ((3 < uVar1) || (param_1[(long)(int)uVar1 + 0x19] == 0)) {
      lVar10 = *param_1;
      *(uint *)(lVar10 + 0x2c) = uVar1;
      *(undefined4 *)(lVar10 + 0x28) = 0x36;
      lift_icall((void *)(*param_1), param_1);
    }
    pvVar9 = (void *)lift_icall((void *)(param_1[1]), param_1,1,0x84);
    pvVar9 = memcpy(pvVar9,(void *)param_1[(long)(int)uVar1 + 0x19],0x84);
    *(void **)(lVar8 + 0x50) = pvVar9;
    iVar7 = (int)param_1[0x38];
  }
  if (1 < iVar7) {
    lVar8 = param_1[0x3a];
    if (*(long *)(lVar8 + 0x50) == 0) {
      uVar1 = *(uint *)(lVar8 + 0x10);
      if ((3 < uVar1) || (param_1[(long)(int)uVar1 + 0x19] == 0)) {
        lVar10 = *param_1;
        *(uint *)(lVar10 + 0x2c) = uVar1;
        *(undefined4 *)(lVar10 + 0x28) = 0x36;
        lift_icall((void *)(*param_1), param_1);
      }
      pvVar9 = (void *)lift_icall((void *)(param_1[1]), param_1,1,0x84);
      pvVar9 = memcpy(pvVar9,(void *)param_1[(long)(int)uVar1 + 0x19],0x84);
      *(void **)(lVar8 + 0x50) = pvVar9;
      iVar7 = (int)param_1[0x38];
    }
    if (2 < iVar7) {
      lVar8 = param_1[0x3b];
      if (*(long *)(lVar8 + 0x50) == 0) {
        uVar1 = *(uint *)(lVar8 + 0x10);
        if ((3 < uVar1) || (param_1[(long)(int)uVar1 + 0x19] == 0)) {
          lVar10 = *param_1;
          *(uint *)(lVar10 + 0x2c) = uVar1;
          *(undefined4 *)(lVar10 + 0x28) = 0x36;
          lift_icall((void *)(*param_1), param_1);
        }
        pvVar9 = (void *)lift_icall((void *)(param_1[1]), param_1,1,0x84);
        pvVar9 = memcpy(pvVar9,(void *)param_1[(long)(int)uVar1 + 0x19],0x84);
        *(void **)(lVar8 + 0x50) = pvVar9;
        iVar7 = (int)param_1[0x38];
      }
      if ((3 < iVar7) && (lVar8 = param_1[0x3c], *(long *)(lVar8 + 0x50) == 0)) {
        uVar1 = *(uint *)(lVar8 + 0x10);
        if ((3 < uVar1) || (param_1[(long)(int)uVar1 + 0x19] == 0)) {
          lVar10 = *param_1;
          *(uint *)(lVar10 + 0x2c) = uVar1;
          *(undefined4 *)(lVar10 + 0x28) = 0x36;
          lift_icall((void *)(*param_1), param_1);
        }
        pvVar9 = (void *)lift_icall((void *)(param_1[1]), param_1,1,0x84);
        pvVar9 = memcpy(pvVar9,(void *)param_1[(long)(int)uVar1 + 0x19],0x84);
        *(void **)(lVar8 + 0x50) = pvVar9;
      }
    }
  }
LAB_0098550c:
  lift_icall((void *)(param_1[0x4e]), param_1);
  lift_icall((void *)(param_1[0x4a]), param_1);
  *(undefined8 *)param_1[0x4c] = *(undefined8 *)(param_1[0x4a] + 8);
  return;
}


static lift_fn_register lift_reg_FUN_00985298(0x885298UL, (void *)static_cast<void (*)(long *)>(&FUN_00985298));
