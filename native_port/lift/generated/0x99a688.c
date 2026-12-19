#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" undefined8 FUN_0099ae60(long *param_1,long param_2) LIFT_C_LABEL("FUN_0099ae60");
extern "C" undefined8 FUN_0099b1f0(long *param_1,long *param_2) LIFT_C_LABEL("FUN_0099b1f0");
extern "C" undefined8 FUN_0099b3f8(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_0099b3f8");
// FUN_0099a688 @ 0x99a688

void FUN_0099a688(long *param_1) LIFT_C_LABEL("FUN_0099a688");
void FUN_0099a688(long *param_1)

{
  undefined4 uVar1;
  int iVar2;
  ulong uVar3;
  void *__s;
  int iVar4;
  undefined8 *puVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  undefined4 *puVar9;
  uint uVar10;
  int *piVar11;
  long lVar12;
  long *plVar13;
  int iVar14;
  
  lVar12 = param_1[0x4e];
  if (*(int *)((long)param_1 + 0x13c) == 0) {
    if ((((*(int *)((long)param_1 + 0x21c) != 0) || (*(int *)((long)param_1 + 0x224) != 0)) ||
        ((int)param_1[0x45] != 0)) ||
       (((int)param_1[0x44] < 0x40 && ((int)param_1[0x44] != (int)param_1[0x47])))) {
      lVar8 = *param_1;
      *(undefined4 *)(lVar8 + 0x28) = 0x7d;
      lift_icall((void *)(lVar8 + 8), param_1,0xffffffff);
    }
    iVar2 = (int)param_1[0x38];
    *(void **)(lVar12 + 8) = lift_code_addr((const void *)FUN_0099ae60);
    goto LAB_0099a820;
  }
  iVar4 = *(int *)((long)param_1 + 0x21c);
  iVar2 = (int)param_1[0x44];
  if (iVar4 == 0) {
    if (iVar2 == 0) goto LAB_0099a920;
LAB_0099a6c0:
    lVar8 = *param_1;
    *(int *)(lVar8 + 0x2c) = iVar4;
    *(undefined4 *)(lVar8 + 0x28) = 0x11;
    *(int *)(*param_1 + 0x30) = (int)param_1[0x44];
    *(undefined4 *)(*param_1 + 0x34) = *(undefined4 *)((long)param_1 + 0x224);
    *(int *)(*param_1 + 0x38) = (int)param_1[0x45];
    lift_icall((void *)(*param_1), param_1);
    iVar4 = *(int *)((long)param_1 + 0x21c);
  }
  else {
    if (((iVar2 < iVar4) || ((int)param_1[0x47] < iVar2)) || ((int)param_1[0x38] != 1))
    goto LAB_0099a6c0;
LAB_0099a920:
    if (((*(int *)((long)param_1 + 0x224) != 0) &&
        (*(int *)((long)param_1 + 0x224) + -1 != (int)param_1[0x45])) || (0xd < (int)param_1[0x45]))
    goto LAB_0099a6c0;
  }
  iVar2 = (int)param_1[0x38];
  if (0 < iVar2) {
    plVar13 = (long *)(param_1 + 0x39);
    iVar14 = 0;
    do {
      lVar8 = param_1[0x18];
      uVar10 = *(uint *)(*plVar13 + 4);
      uVar3 = -(ulong)(uVar10 >> 0x1f) & 0xffffff0000000000 | (ulong)uVar10 << 8;
      iVar2 = 0;
      if ((iVar4 != 0) && (iVar2 = iVar4, *(int *)(lVar8 + uVar3) < 0)) {
        lVar7 = *param_1;
        *(uint *)(lVar7 + 0x2c) = uVar10;
        *(undefined4 *)(lVar7 + 0x28) = 0x76;
        *(undefined4 *)(*param_1 + 0x30) = 0;
        lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
        iVar2 = *(int *)((long)param_1 + 0x21c);
      }
      iVar4 = iVar2;
      if (iVar4 <= (int)param_1[0x44]) {
        piVar11 = (int *)(lVar8 + uVar3 + (long)iVar4 * 4);
        do {
          iVar2 = *piVar11;
          if (iVar2 < 0) {
            iVar2 = 0;
          }
          if (*(int *)((long)param_1 + 0x224) != iVar2) {
            lVar8 = *param_1;
            *(uint *)(lVar8 + 0x2c) = uVar10;
            *(undefined4 *)(lVar8 + 0x28) = 0x76;
            *(int *)(*param_1 + 0x30) = iVar4;
            lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
          }
          iVar4 = iVar4 + 1;
          *piVar11 = (int)param_1[0x45];
          piVar11 = (int *)(piVar11 + 1);
        } while (iVar4 <= (int)param_1[0x44]);
        iVar4 = *(int *)((long)param_1 + 0x21c);
      }
      iVar2 = (int)param_1[0x38];
      iVar14 = iVar14 + 1;
      plVar13 = (long *)(plVar13 + 1);
    } while (iVar14 < iVar2);
  }
  if (*(int *)((long)param_1 + 0x224) == 0) {
    if (iVar4 == 0) {
      *(undefined1 **)(lVar12 + 8) = lift_code_addr(LAB_0099b6c0);
    }
    else {
      *(undefined1 **)(lVar12 + 8) = lift_code_addr(LAB_0099b4b0);
    }
  }
  else if (iVar4 == 0) {
    *(void **)(lVar12 + 8) = lift_code_addr((const void *)FUN_0099b3f8);
  }
  else {
    *(void **)(lVar12 + 8) = lift_code_addr((const void *)FUN_0099b1f0);
  }
LAB_0099a820:
  if (0 < iVar2) {
    plVar13 = (long *)(param_1 + 0x39);
    puVar9 = (undefined4 *)(lVar12 + 0x2c);
    iVar4 = 0;
    do {
      lVar8 = *plVar13;
      if (*(int *)((long)param_1 + 0x13c) == 0) {
LAB_0099a854:
        uVar10 = *(uint *)(lVar8 + 0x14);
        if (uVar10 < 0x10) {
          lVar7 = lVar12 + (long)(int)uVar10 * 8;
          puVar5 = (undefined8 *)(*(undefined8 **)(lVar7 + 0x50));
          if (puVar5 == (undefined8 *)0x0) goto LAB_0099a96c;
LAB_0099a86c:
          *puVar5 = (undefined8)(0);
          puVar5[1] = (undefined8)(0);
          puVar5[2] = (undefined8)(0);
          puVar5[3] = (undefined8)(0);
          puVar5[4] = (undefined8)(0);
          puVar5[5] = (undefined8)(0);
          puVar5[6] = (undefined8)(0);
          puVar5[7] = (undefined8)(0);
          *puVar9 = 0;
          iVar2 = *(int *)((long)param_1 + 0x13c);
          puVar9[4] = 0;
          if (iVar2 != 0) goto LAB_0099a9ac;
LAB_0099a88c:
          if ((int)param_1[0x47] != 0) goto LAB_0099a894;
        }
        else {
          lVar6 = *param_1;
          *(uint *)(lVar6 + 0x2c) = uVar10;
          lVar7 = lVar12 + (long)(int)uVar10 * 8;
          *(undefined4 *)(lVar6 + 0x28) = 0x32;
          lift_icall((void *)(*param_1), param_1);
          puVar5 = (undefined8 *)(*(undefined8 **)(lVar7 + 0x50));
          if (puVar5 != (undefined8 *)0x0) goto LAB_0099a86c;
LAB_0099a96c:
          puVar5 = (undefined8 *)lift_icall((void *)(param_1[1]), param_1,1,0x40);
          *(undefined8 **)(lVar7 + 0x50) = puVar5;
          *puVar5 = (undefined8)(0);
          puVar5[1] = (undefined8)(0);
          puVar5[2] = (undefined8)(0);
          puVar5[3] = (undefined8)(0);
          puVar5[4] = (undefined8)(0);
          puVar5[5] = (undefined8)(0);
          puVar5[6] = (undefined8)(0);
          puVar5[7] = (undefined8)(0);
          *puVar9 = 0;
          iVar2 = *(int *)((long)param_1 + 0x13c);
          puVar9[4] = 0;
          if (iVar2 == 0) goto LAB_0099a88c;
LAB_0099a9ac:
          if (*(int *)((long)param_1 + 0x21c) != 0) {
            uVar10 = *(uint *)(lVar8 + 0x18);
            if (0xf < uVar10) goto LAB_0099a9c0;
LAB_0099a8a0:
            lVar8 = lVar12 + (long)(int)uVar10 * 8;
            __s = *(void **)(lVar8 + 0xd0);
            goto joined_r0x0099a9e4;
          }
        }
LAB_0099a8b8:
        iVar2 = (int)param_1[0x38];
      }
      else {
        if (*(int *)((long)param_1 + 0x21c) != 0) {
LAB_0099a894:
          uVar10 = *(uint *)(lVar8 + 0x18);
          if (uVar10 < 0x10) goto LAB_0099a8a0;
LAB_0099a9c0:
          lVar7 = *param_1;
          *(uint *)(lVar7 + 0x2c) = uVar10;
          lVar8 = lVar12 + (long)(int)uVar10 * 8;
          *(undefined4 *)(lVar7 + 0x28) = 0x32;
          lift_icall((void *)(*param_1), param_1);
          __s = *(void **)(lVar8 + 0xd0);
joined_r0x0099a9e4:
          if (__s == (void *)0x0) {
            __s = (void *)lift_icall((void *)(param_1[1]), param_1,1,0x100);
            *(void **)(lVar8 + 0xd0) = __s;
          }
          memset(__s,0,0x100);
          goto LAB_0099a8b8;
        }
        if (*(int *)((long)param_1 + 0x224) == 0) goto LAB_0099a854;
      }
      iVar4 = iVar4 + 1;
      plVar13 = (long *)(plVar13 + 1);
      puVar9 = (undefined4 *)(puVar9 + 1);
    } while (iVar4 < iVar2);
  }
  uVar1 = *(undefined4 *)((long)param_1 + 0x174);
  *(undefined8 *)(lVar12 + 0x18) = 0;
  *(undefined8 *)(lVar12 + 0x20) = 0;
  *(undefined4 *)(lVar12 + 0x28) = 0xfffffff0;
  *(undefined4 *)(lVar12 + 0x4c) = uVar1;
  return;
}


static lift_fn_register lift_reg_FUN_0099a688(0x89a688UL, (void *)static_cast<void (*)(long *)>(&FUN_0099a688));
