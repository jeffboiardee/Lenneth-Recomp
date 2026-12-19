#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" unsigned long FUN_008488f0(long *param_1,long *param_2,long *param_3) LIFT_C_LABEL("FUN_008488f0");
// FUN_00847858 @ 0x847858

void FUN_00847858(long *param_1,long *param_2,long *param_3) LIFT_C_LABEL("FUN_00847858");
void FUN_00847858(long *param_1,long *param_2,long *param_3)

{
  long *plVar1;
  int iVar2;
  long lVar3;
  int iVar4;
  ulong uVar5;
  ulong uVar6;
  long *plVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long *plVar12;
  long *plVar13;
  long *plVar14;
  long lVar15;
  long *plVar16;
  long lVar17;
  long *local_a0;
  undefined8 local_88;
  undefined8 local_80 [2];
  undefined8 *local_70;
  long local_68;
  
  lVar3 = tpidr_el0;
  local_68 = *(long *)(lVar3 + 0x28);
  local_a0 = (long *)(param_2);
LAB_008478a4:
  plVar14 = (long *)(local_a0 + -1);
  plVar7 = (long *)(param_1);
LAB_008478c0:
  param_1 = plVar7;
  lVar8 = (long)local_a0 - (long)param_1;
  uVar6 = lVar8 >> 3;
  switch(uVar6) {
  case 0:
  case 1:
    goto switchD_00847eb0_caseD_0;
  case 2:
    lVar9 = *param_3;
    lVar11 = *param_1;
    local_70 = (undefined8 *)(local_80);
    local_80[0] = *(undefined8 *)(local_a0[-1] + 0x68);
    lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    local_88 = *(undefined8 *)(lVar11 + 0x68);
    iVar4 = *(int *)(lVar8 + 0x18);
    local_70 = (undefined8 *)(&local_88);
    lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    if (*(int *)(lVar8 + 0x18) < iVar4) {
      lVar8 = *param_1;
      *param_1 = local_a0[-1];
      local_a0[-1] = lVar8;
    }
    goto switchD_00847eb0_caseD_0;
  case 3:
    FUN_00848134(param_1,param_1 + 1,plVar14,param_3);
    goto switchD_00847eb0_caseD_0;
  case 4:
    FUN_008483f0(param_1,param_1 + 1,param_1 + 2,plVar14,param_3);
    goto switchD_00847eb0_caseD_0;
  case 5:
    FUN_00848628(param_1,param_1 + 1,param_1 + 2,param_1 + 3,plVar14,param_3);
    goto switchD_00847eb0_caseD_0;
  }
  if (lVar8 < 0xf8) {
    FUN_00848134(param_1,param_1 + 1,param_1 + 2,param_3);
    if (param_1 + 3 == local_a0) goto switchD_00847eb0_caseD_0;
    lVar8 = 0;
    plVar7 = (long *)(param_1 + 3);
    plVar14 = (long *)(param_1 + 2);
    goto LAB_00847fa8;
  }
  uVar5 = uVar6;
  if ((long)uVar6 < 0) {
    uVar5 = uVar6 + 1;
  }
  plVar7 = (long *)((long)param_1 + (uVar5 & 0x3ffffffffffffffe) * 4);
  if (lVar8 < 0x1f39) {
    iVar4 = FUN_00848134(param_1,plVar7,plVar14,param_3);
  }
  else {
    uVar5 = uVar6 + 3;
    if (-1 < (long)uVar6) {
      uVar5 = uVar6;
    }
    lVar8 = (uVar5 & 0x7ffffffffffffffc) * 2;
    iVar4 = FUN_00848628(param_1,(long)param_1 + lVar8,plVar7,(long)plVar7 + lVar8,plVar14,param_3);
  }
  lVar9 = *param_3;
  lVar11 = *plVar7;
  local_80[0] = *(undefined8 *)(*param_1 + 0x68);
  local_70 = (undefined8 *)(local_80);
  lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
  local_88 = *(undefined8 *)(lVar11 + 0x68);
  iVar2 = *(int *)(lVar8 + 0x18);
  local_70 = (undefined8 *)(&local_88);
  lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
  if (*(int *)(lVar8 + 0x18) < iVar2) {
    plVar12 = (long *)(plVar14);
  }
  else {
    plVar13 = (long *)(local_a0 + -2);
    do {
      plVar12 = (long *)(plVar13);
      if (param_1 == plVar12) {
        plVar13 = (long *)(param_1 + 1);
        lVar9 = *param_3;
        local_80[0] = *(undefined8 *)(*param_1 + 0x68);
        lVar11 = *plVar14;
        local_70 = (undefined8 *)(local_80);
        lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        local_88 = *(undefined8 *)(lVar11 + 0x68);
        iVar4 = *(int *)(lVar8 + 0x18);
        local_70 = (undefined8 *)(&local_88);
        lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        if (*(int *)(lVar8 + 0x18) < iVar4) goto LAB_00847d78;
        if (plVar13 == plVar14) goto switchD_00847eb0_caseD_0;
        plVar13 = (long *)(param_1 + 2);
        goto LAB_00847c80;
      }
      lVar9 = *param_3;
      lVar11 = *plVar7;
      local_80[0] = *(undefined8 *)(*plVar12 + 0x68);
      local_70 = (undefined8 *)(local_80);
      lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
      local_88 = *(undefined8 *)(lVar11 + 0x68);
      iVar2 = *(int *)(lVar8 + 0x18);
      local_70 = (undefined8 *)(&local_88);
      lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
      plVar13 = (long *)(plVar12 + -1);
    } while (iVar2 <= *(int *)(lVar8 + 0x18));
    lVar8 = *param_1;
    iVar4 = iVar4 + 1;
    *param_1 = *plVar12;
    *plVar12 = lVar8;
  }
  plVar13 = (long *)(param_1 + 1);
  if (plVar13 < plVar12) {
    plVar16 = (long *)(plVar13);
    while( true ) {
      plVar13 = (long *)(plVar16 + -1);
      do {
        plVar16 = (long *)(plVar13);
        plVar13 = (long *)(plVar16 + 1);
        lVar9 = *param_3;
        lVar11 = *plVar7;
        local_80[0] = *(undefined8 *)(*plVar13 + 0x68);
        local_70 = (undefined8 *)(local_80);
        lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        local_88 = *(undefined8 *)(lVar11 + 0x68);
        iVar2 = *(int *)(lVar8 + 0x18);
        local_70 = (undefined8 *)(&local_88);
        lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
      } while (*(int *)(lVar8 + 0x18) < iVar2);
      plVar16 = (long *)(plVar16 + 2);
      do {
        plVar12 = (long *)(plVar12 + -1);
        lVar9 = *param_3;
        lVar11 = *plVar7;
        local_80[0] = *(undefined8 *)(*plVar12 + 0x68);
        local_70 = (undefined8 *)(local_80);
        lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        local_88 = *(undefined8 *)(lVar11 + 0x68);
        iVar2 = *(int *)(lVar8 + 0x18);
        local_70 = (undefined8 *)(&local_88);
        lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
      } while (iVar2 <= *(int *)(lVar8 + 0x18));
      if (plVar12 < plVar13) break;
      lVar8 = *plVar13;
      iVar4 = iVar4 + 1;
      *plVar13 = *plVar12;
      *plVar12 = lVar8;
      plVar1 = (long *)(plVar12);
      if (plVar7 != plVar13) {
        plVar1 = (long *)(plVar7);
      }
      plVar7 = (long *)(plVar1);
    }
  }
  if (plVar13 != plVar7) {
    lVar9 = *param_3;
    lVar11 = *plVar13;
    local_80[0] = *(undefined8 *)(*plVar7 + 0x68);
    local_70 = (undefined8 *)(local_80);
    lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    local_88 = *(undefined8 *)(lVar11 + 0x68);
    iVar2 = *(int *)(lVar8 + 0x18);
    local_70 = (undefined8 *)(&local_88);
    lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    if (*(int *)(lVar8 + 0x18) < iVar2) {
      lVar8 = *plVar13;
      iVar4 = iVar4 + 1;
      *plVar13 = *plVar7;
      *plVar7 = lVar8;
    }
  }
  if (iVar4 == 0) {
    uVar6 = (decltype(uVar6))FUN_008488f0((long *)(param_1), (long *)(plVar13), (long *)(param_3));
    uVar5 = (decltype(uVar5))FUN_008488f0((long *)(plVar13 + 1), (long *)(local_a0), (long *)(param_3));
    if ((uVar5 & 1) != 0) goto LAB_00847e90;
    plVar7 = (long *)(plVar13 + 1);
    if ((uVar6 & 1) != 0) goto LAB_008478c0;
  }
  if ((long)local_a0 - (long)plVar13 <= (long)plVar13 - (long)param_1) {
    FUN_00847858(plVar13 + 1,local_a0,param_3);
    local_a0 = (long *)(plVar13);
    goto LAB_008478a4;
  }
  FUN_00847858(param_1,plVar13,param_3);
  plVar7 = (long *)(plVar13 + 1);
  goto LAB_008478c0;
LAB_00847c80:
  lVar9 = *param_3;
  lVar11 = plVar13[-1];
  local_80[0] = *(undefined8 *)(*param_1 + 0x68);
  local_70 = (undefined8 *)(local_80);
  lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
  local_88 = *(undefined8 *)(lVar11 + 0x68);
  iVar4 = *(int *)(lVar8 + 0x18);
  local_70 = (undefined8 *)(&local_88);
  lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
  if (*(int *)(lVar8 + 0x18) < iVar4) goto LAB_00847d64;
  plVar13 = (long *)(plVar13 + 1);
  if (local_a0 == plVar13) goto switchD_00847eb0_caseD_0;
  goto LAB_00847c80;
LAB_00847d64:
  lVar8 = plVar13[-1];
  plVar13[-1] = *plVar14;
  *plVar14 = lVar8;
LAB_00847d78:
  if (plVar13 == plVar14) goto switchD_00847eb0_caseD_0;
  plVar12 = (long *)(plVar14);
  while( true ) {
    plVar7 = (long *)(plVar13 + -1);
    do {
      plVar13 = (long *)(plVar7);
      plVar7 = (long *)(plVar13 + 1);
      lVar11 = *plVar7;
      lVar9 = *param_3;
      local_80[0] = *(undefined8 *)(*param_1 + 0x68);
      local_70 = (undefined8 *)(local_80);
      lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
      local_88 = *(undefined8 *)(lVar11 + 0x68);
      iVar4 = *(int *)(lVar8 + 0x18);
      local_70 = (undefined8 *)(&local_88);
      lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    } while (iVar4 <= *(int *)(lVar8 + 0x18));
    plVar13 = (long *)(plVar13 + 2);
    do {
      plVar12 = (long *)(plVar12 + -1);
      lVar11 = *plVar12;
      lVar9 = *param_3;
      local_80[0] = *(undefined8 *)(*param_1 + 0x68);
      local_70 = (undefined8 *)(local_80);
      lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
      local_88 = *(undefined8 *)(lVar11 + 0x68);
      iVar4 = *(int *)(lVar8 + 0x18);
      local_70 = (undefined8 *)(&local_88);
      lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar9 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    } while (*(int *)(lVar8 + 0x18) < iVar4);
    if (plVar12 <= plVar7) break;
    lVar8 = *plVar7;
    *plVar7 = *plVar12;
    *plVar12 = lVar8;
  }
  goto LAB_008478c0;
LAB_00847e90:
  local_a0 = (long *)(plVar13);
  if ((uVar6 & 1) != 0) goto switchD_00847eb0_caseD_0;
  goto LAB_008478a4;
LAB_00847fa8:
  do {
    plVar13 = (long *)(plVar7);
    lVar11 = *param_3;
    lVar17 = *plVar14;
    local_80[0] = *(undefined8 *)(*plVar13 + 0x68);
    local_70 = (undefined8 *)(local_80);
    lVar9 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar11 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    local_88 = *(undefined8 *)(lVar17 + 0x68);
    iVar4 = *(int *)(lVar9 + 0x18);
    local_70 = (undefined8 *)(&local_88);
    lVar9 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar11 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    if (*(int *)(lVar9 + 0x18) < iVar4) {
      lVar11 = *plVar13;
      lVar9 = lVar8;
      do {
        lVar17 = lVar9;
        *(undefined8 *)((long)param_1 + lVar17 + 0x18) =
             *(undefined8 *)((long)param_1 + lVar17 + 0x10);
        if (lVar17 == -0x10) {
          plVar7 = (long *)(param_1);
          goto LAB_00847f8c;
        }
        lVar10 = *param_3;
        local_80[0] = *(undefined8 *)(lVar11 + 0x68);
        lVar15 = *(long *)((long)param_1 + lVar17 + 8);
        local_70 = (undefined8 *)(local_80);
        lVar9 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar10 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        local_88 = *(undefined8 *)(lVar15 + 0x68);
        iVar4 = *(int *)(lVar9 + 0x18);
        local_70 = (undefined8 *)(&local_88);
        lVar10 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar10 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        lVar9 = lVar17 + -8;
      } while (*(int *)(lVar10 + 0x18) < iVar4);
      plVar7 = (long *)((long)param_1 + lVar17 + 0x10);
LAB_00847f8c:
      *plVar7 = lVar11;
    }
    lVar8 = lVar8 + 8;
    plVar7 = (long *)(plVar13 + 1);
    plVar14 = (long *)(plVar13);
  } while (plVar13 + 1 != local_a0);
switchD_00847eb0_caseD_0:
  if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_FUN_00847858(0x747858UL, (void *)static_cast<void (*)(long *, long *, long *)>(&FUN_00847858));
