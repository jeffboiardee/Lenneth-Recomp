#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_008488f0 @ 0x8488f0

unsigned long FUN_008488f0(long *param_1,long *param_2,long *param_3) LIFT_C_LABEL("FUN_008488f0");
unsigned long FUN_008488f0(long *param_1,long *param_2,long *param_3)

{
  int iVar1;
  long lVar2;
  bool bVar3;
  long lVar4;
  long *plVar5;
  long *plVar6;
  long lVar7;
  long lVar8;
  long *plVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  int local_94;
  undefined8 local_88;
  undefined8 local_80 [2];
  undefined8 *local_70;
  long local_68;
  
  lVar2 = tpidr_el0;
  local_68 = *(long *)(lVar2 + 0x28);
  bVar3 = true;
  switch((long)param_2 - (long)param_1 >> 3) {
  case 0:
  case 1:
    goto switchD_00848950_caseD_0;
  case 2:
    lVar4 = *param_3;
    lVar7 = *param_1;
    local_80[0] = *(undefined8 *)(param_2[-1] + 0x68);
    local_70 = (undefined8 *)(local_80);
    lVar12 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar4 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    local_88 = *(undefined8 *)(lVar7 + 0x68);
    iVar1 = *(int *)(lVar12 + 0x18);
    local_70 = (undefined8 *)(&local_88);
    lVar12 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar4 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
    if (*(int *)(lVar12 + 0x18) < iVar1) {
      lVar12 = *param_1;
      bVar3 = true;
      *param_1 = param_2[-1];
      param_2[-1] = lVar12;
      goto switchD_00848950_caseD_0;
    }
    break;
  case 3:
    FUN_00848134(param_1,param_1 + 1,param_2 + -1,param_3);
    bVar3 = true;
    goto switchD_00848950_caseD_0;
  case 4:
    FUN_008483f0(param_1,param_1 + 1,param_1 + 2,param_2 + -1,param_3);
    break;
  case 5:
    FUN_00848628(param_1,param_1 + 1,param_1 + 2,param_1 + 3,param_2 + -1,param_3);
    bVar3 = true;
    goto switchD_00848950_caseD_0;
  default:
    FUN_00848134(param_1,param_1 + 1,param_1 + 2,param_3);
    if (param_1 + 3 != param_2) {
      lVar12 = 0;
      local_94 = 0;
      plVar5 = (long *)(param_1 + 3);
      plVar9 = (long *)(param_1 + 2);
      do {
        plVar6 = (long *)(plVar5);
        lVar7 = *param_3;
        lVar10 = *plVar9;
        local_80[0] = *(undefined8 *)(*plVar6 + 0x68);
        local_70 = (undefined8 *)(local_80);
        lVar4 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar7 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        local_88 = *(undefined8 *)(lVar10 + 0x68);
        iVar1 = *(int *)(lVar4 + 0x18);
        local_70 = (undefined8 *)(&local_88);
        lVar4 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar7 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
        if (*(int *)(lVar4 + 0x18) < iVar1) {
          lVar7 = *plVar6;
          lVar4 = lVar12;
          do {
            lVar10 = lVar4;
            *(undefined8 *)((long)param_1 + lVar10 + 0x18) =
                 *(undefined8 *)((long)param_1 + lVar10 + 0x10);
            if (lVar10 == -0x10) {
              plVar5 = (long *)(param_1);
              goto LAB_00848a48;
            }
            lVar8 = *param_3;
            local_80[0] = *(undefined8 *)(lVar7 + 0x68);
            lVar11 = *(long *)((long)param_1 + lVar10 + 8);
            local_70 = (undefined8 *)(local_80);
            lVar4 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar8 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
            local_88 = *(undefined8 *)(lVar11 + 0x68);
            iVar1 = *(int *)(lVar4 + 0x18);
            local_70 = (undefined8 *)(&local_88);
            lVar8 = (long)ndk_umap::emplace_unique<void *, int>((ndk_umap::Table *)(lVar8 + 0x88), (void *)**(cocos2d::Node ***)&local_70, 0);
            lVar4 = lVar10 + -8;
          } while (*(int *)(lVar8 + 0x18) < iVar1);
          plVar5 = (long *)((long)param_1 + lVar10 + 0x10);
LAB_00848a48:
          *plVar5 = lVar7;
          local_94 = local_94 + 1;
          if (local_94 == 8) {
            bVar3 = plVar6 + 1 == param_2;
            goto switchD_00848950_caseD_0;
          }
        }
        lVar12 = lVar12 + 8;
        plVar5 = (long *)(plVar6 + 1);
        plVar9 = (long *)(plVar6);
      } while (plVar6 + 1 != param_2);
      bVar3 = true;
      goto switchD_00848950_caseD_0;
    }
  }
  bVar3 = true;
switchD_00848950_caseD_0:
  if (*(long *)(lVar2 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return bVar3;
}


static lift_fn_register lift_reg_FUN_008488f0(0x7488f0UL, (void *)static_cast<unsigned long (*)(long *, long *, long *)>(&FUN_008488f0));
