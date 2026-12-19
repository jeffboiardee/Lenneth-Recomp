#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0099fbe4(long *param_1,int param_2,uint param_3,long *param_4) LIFT_C_LABEL("FUN_0099fbe4");
extern "C" void FUN_009a0834(long *param_1,uint param_2,long *param_3) LIFT_C_LABEL("FUN_009a0834");
extern "C" undefined8 FUN_009a1b44(long param_1,long *param_2) LIFT_C_LABEL("FUN_009a1b44");
extern "C" undefined8 FUN_009a1e48(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_009a1e48");
// FUN_009a1404 @ 0x9a1404

void FUN_009a1404(long *param_1) LIFT_C_LABEL("FUN_009a1404");
void FUN_009a1404(long *param_1)

{
  undefined8 *puVar1;
  int iVar2;
  ulong uVar3;
  undefined1 *puVar4;
  undefined8 *puVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  int *piVar9;
  int *piVar10;
  uint uVar11;
  uint uVar12;
  long *plVar13;
  undefined4 *puVar14;
  int iVar15;
  long lVar16;
  
  lVar16 = param_1[0x4e];
  if (*(int *)((long)param_1 + 0x13c) == 0) {
    if (((*(int *)((long)param_1 + 0x21c) == 0) && (*(int *)((long)param_1 + 0x224) == 0)) &&
       ((int)param_1[0x45] == 0)) {
      if ((int)param_1[0x27] == 0) {
        iVar6 = (int)param_1[0x44];
        if (iVar6 < 0x40) goto LAB_009a158c;
        goto LAB_009a15b4;
      }
      iVar6 = (int)param_1[0x44];
LAB_009a158c:
      if ((int)param_1[0x47] != iVar6) goto LAB_009a1598;
    }
    else {
LAB_009a1598:
      lVar7 = *param_1;
      *(undefined4 *)(lVar7 + 0x28) = 0x7d;
      lift_icall((void *)(lVar7 + 8), param_1,0xffffffff);
LAB_009a15b4:
      iVar6 = (int)param_1[0x47];
    }
    if (iVar6 == 0x3f) {
      puVar4 = (undefined1 *)(lift_code_addr(LAB_009a2288));
    }
    else {
      puVar4 = (undefined1 *)(lift_code_addr(LAB_009a279c));
    }
    lVar7 = param_1[0x38];
    *(undefined1 **)(lVar16 + 8) = puVar4;
    if (0 < (int)lVar7) {
      plVar13 = (long *)(param_1 + 0x39);
      iVar6 = 0;
      puVar14 = (undefined4 *)(lVar16 + 0x2c);
      do {
        lVar7 = *plVar13;
        FUN_0099fbe4((long *)(param_1), (int)(1), (uint)(*(undefined4 *)(lVar7 + 0x14)), (long *)(lVar16 + ((long)*(int *)(lVar7 + 0x14) + 0xe) * 8));
        if ((int)param_1[0x47] != 0) {
          FUN_009a0834((long *)(param_1), (uint)(*(int *)(lVar7 + 0x18)), (long *)(lVar16 + ((long)*(int *)(lVar7 + 0x18) + 0x12) * 8));
        }
        *puVar14 = 0;
        iVar6 = iVar6 + 1;
        plVar13 = (long *)(plVar13 + 1);
        puVar14 = (undefined4 *)(puVar14 + 1);
      } while (iVar6 < (int)param_1[0x38]);
    }
    if (0 < (int)param_1[0x3e]) {
      piVar9 = (int *)((long)param_1 + 500);
      puVar5 = (undefined8 *)(lVar16 + 0xb0);
      piVar10 = (int *)(lVar16 + 0x150);
      puVar1 = (undefined8 *)(lVar16 + ((ulong)((int)param_1[0x3e] - 1) + 0x17) * 8);
      do {
        while( true ) {
          lVar7 = param_1[(long)*piVar9 + 0x39];
          iVar2 = *(int *)(lVar7 + 0x18);
          iVar6 = *(int *)(lVar7 + 0x34);
          *puVar5 = (undefined8)(*(undefined8 *)(lVar16 + ((long)*(int *)(lVar7 + 0x14) + 0xe) * 8));
          puVar5[10] = (undefined8)(*(undefined8 *)(lVar16 + ((long)iVar2 + 0x12) * 8));
          if (iVar6 != 0) break;
          puVar5 = (undefined8 *)(puVar5 + 1);
          *piVar10 = 0;
          piVar9 = (int *)(piVar9 + 1);
          piVar10 = (int *)(piVar10 + 1);
          if (puVar5 == puVar1) goto LAB_009a171c;
        }
        iVar6 = *(int *)(lVar7 + 0x28);
        iVar2 = *(int *)(lVar7 + 0x24);
        switch((int)param_1[0x47]) {
        case 0:
          *piVar10 = 1;
          break;
        default:
          uVar11 = iVar6 - 1;
          uVar12 = iVar2 - 1;
          if (7 < uVar11) {
            uVar11 = 7;
          }
          if (7 < uVar12) {
            uVar12 = 7;
          }
          *piVar10 = *(int *)(&DAT_00a6b1e0 +
                             ((-(ulong)(uVar11 >> 0x1f) & 0xfffffff800000000 | (ulong)uVar11 << 3) +
                             (long)(int)uVar12) * 4) + 1;
          break;
        case 3:
          uVar11 = iVar6 - 1;
          uVar12 = iVar2 - 1;
          if (1 < uVar11) {
            uVar11 = 1;
          }
          if (1 < uVar12) {
            uVar12 = 1;
          }
          *piVar10 = *(int *)(&DAT_00a6af90 +
                             ((-(ulong)(uVar11 >> 0x1f) & 0xfffffffe00000000 | (ulong)uVar11 << 1) +
                             (long)(int)uVar12) * 4) + 1;
          break;
        case 8:
          uVar11 = iVar6 - 1;
          uVar12 = iVar2 - 1;
          if (2 < uVar11) {
            uVar11 = 2;
          }
          if (2 < uVar12) {
            uVar12 = 2;
          }
          *piVar10 = *(int *)(&DAT_00a6afa0 + ((long)(int)uVar11 * 3 + (long)(int)uVar12) * 4) + 1;
          break;
        case 0xf:
          uVar11 = iVar6 - 1;
          uVar12 = iVar2 - 1;
          if (3 < uVar11) {
            uVar11 = 3;
          }
          if (3 < uVar12) {
            uVar12 = 3;
          }
          *piVar10 = *(int *)(&DAT_00a6afd0 +
                             ((-(ulong)(uVar11 >> 0x1f) & 0xfffffffc00000000 | (ulong)uVar11 << 2) +
                             (long)(int)uVar12) * 4) + 1;
          break;
        case 0x18:
          uVar11 = iVar6 - 1;
          uVar12 = iVar2 - 1;
          if (4 < uVar11) {
            uVar11 = 4;
          }
          if (4 < uVar12) {
            uVar12 = 4;
          }
          *piVar10 = *(int *)(&DAT_00a6b010 + ((long)(int)uVar11 * 5 + (long)(int)uVar12) * 4) + 1;
          break;
        case 0x23:
          uVar11 = iVar6 - 1;
          uVar12 = iVar2 - 1;
          if (5 < uVar11) {
            uVar11 = 5;
          }
          if (5 < uVar12) {
            uVar12 = 5;
          }
          *piVar10 = *(int *)(&DAT_00a6b080 + ((long)(int)uVar11 * 6 + (long)(int)uVar12) * 4) + 1;
          break;
        case 0x30:
          uVar11 = iVar6 - 1;
          uVar12 = iVar2 - 1;
          if (6 < uVar11) {
            uVar11 = 6;
          }
          if (6 < uVar12) {
            uVar12 = 6;
          }
          *piVar10 = *(int *)(&DAT_00a6b110 + ((long)(int)uVar11 * 7 + (long)(int)uVar12) * 4) + 1;
        }
        puVar5 = (undefined8 *)(puVar5 + 1);
        piVar9 = (int *)(piVar9 + 1);
        piVar10 = (int *)(piVar10 + 1);
      } while (puVar5 != puVar1);
    }
    goto LAB_009a171c;
  }
  iVar6 = *(int *)((long)param_1 + 0x21c);
  iVar2 = (int)param_1[0x44];
  if (iVar6 == 0) {
    if (iVar2 == 0) goto LAB_009a1768;
LAB_009a143c:
    lVar7 = *param_1;
    *(int *)(lVar7 + 0x2c) = iVar6;
    *(undefined4 *)(lVar7 + 0x28) = 0x11;
    *(int *)(*param_1 + 0x30) = (int)param_1[0x44];
    *(undefined4 *)(*param_1 + 0x34) = *(undefined4 *)((long)param_1 + 0x224);
    *(int *)(*param_1 + 0x38) = (int)param_1[0x45];
    lift_icall((void *)(*param_1), param_1);
    iVar6 = *(int *)((long)param_1 + 0x21c);
  }
  else {
    if (((iVar2 < iVar6) || ((int)param_1[0x47] < iVar2)) || ((int)param_1[0x38] != 1))
    goto LAB_009a143c;
LAB_009a1768:
    if (((*(int *)((long)param_1 + 0x224) != 0) &&
        (*(int *)((long)param_1 + 0x224) + -1 != (int)param_1[0x45])) || (0xd < (int)param_1[0x45]))
    goto LAB_009a143c;
  }
  iVar2 = (int)param_1[0x38];
  if (0 < iVar2) {
    plVar13 = (long *)(param_1 + 0x39);
    iVar15 = 0;
    do {
      lVar7 = param_1[0x18];
      uVar11 = *(uint *)(*plVar13 + 4);
      uVar3 = -(ulong)(uVar11 >> 0x1f) & 0xffffff0000000000 | (ulong)uVar11 << 8;
      iVar2 = 0;
      if ((iVar6 != 0) && (iVar2 = iVar6, *(int *)(lVar7 + uVar3) < 0)) {
        lVar8 = *param_1;
        *(uint *)(lVar8 + 0x2c) = uVar11;
        *(undefined4 *)(lVar8 + 0x28) = 0x76;
        *(undefined4 *)(*param_1 + 0x30) = 0;
        lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
        iVar2 = *(int *)((long)param_1 + 0x21c);
      }
      iVar6 = iVar2;
      if (iVar6 <= (int)param_1[0x44]) {
        piVar9 = (int *)(lVar7 + uVar3 + (long)iVar6 * 4);
        do {
          iVar2 = *piVar9;
          if (iVar2 < 0) {
            iVar2 = 0;
          }
          if (*(int *)((long)param_1 + 0x224) != iVar2) {
            lVar7 = *param_1;
            *(uint *)(lVar7 + 0x2c) = uVar11;
            *(undefined4 *)(lVar7 + 0x28) = 0x76;
            *(int *)(*param_1 + 0x30) = iVar6;
            lift_icall((void *)(*param_1 + 8), param_1,0xffffffff);
          }
          iVar6 = iVar6 + 1;
          *piVar9 = (int)param_1[0x45];
          piVar9 = (int *)(piVar9 + 1);
        } while (iVar6 <= (int)param_1[0x44]);
        iVar6 = *(int *)((long)param_1 + 0x21c);
      }
      iVar2 = (int)param_1[0x38];
      iVar15 = iVar15 + 1;
      plVar13 = (long *)(plVar13 + 1);
    } while (iVar15 < iVar2);
  }
  iVar15 = *(int *)((long)param_1 + 0x224);
  if (iVar15 == 0) {
    if (iVar6 != 0) {
      *(void **)(lVar16 + 8) = lift_code_addr((const void *)FUN_009a1b44);
      goto LAB_009a1924;
    }
    *(undefined1 **)(lVar16 + 8) = lift_code_addr(LAB_009a1fd8);
LAB_009a19dc:
    if (0 < iVar2) {
      if (iVar15 == 0) {
        FUN_0099fbe4((long *)(param_1), (int)(1), (uint)(*(int *)(param_1[0x39] + 0x14)), (long *)(lVar16 + (long)*(int *)(param_1[0x39] + 0x14) * 8 + 0x48));
      }
LAB_009a1958:
      *(undefined4 *)(lVar16 + 0x2c) = 0;
      if (1 < (int)param_1[0x38]) {
        if (*(int *)((long)param_1 + 0x21c) == 0) {
          if (*(int *)((long)param_1 + 0x224) == 0) {
            iVar6 = *(int *)(param_1[0x3a] + 0x14);
            FUN_0099fbe4((long *)(param_1), (int)(1), (uint)(iVar6), (long *)(lVar16 + (long)iVar6 * 8 + 0x48));
          }
        }
        else {
          iVar6 = *(int *)(param_1[0x3a] + 0x18);
          lVar7 = lVar16 + ((long)iVar6 + 8) * 8;
          FUN_009a0834((long *)(param_1), (uint)(iVar6), (long *)(lVar7 + 8));
          *(undefined8 *)(lVar16 + 0x68) = *(undefined8 *)(lVar7 + 8);
        }
        *(undefined4 *)(lVar16 + 0x30) = 0;
        if (2 < (int)param_1[0x38]) {
          if (*(int *)((long)param_1 + 0x21c) == 0) {
            if (*(int *)((long)param_1 + 0x224) == 0) {
              iVar6 = *(int *)(param_1[0x3b] + 0x14);
              FUN_0099fbe4((long *)(param_1), (int)(1), (uint)(iVar6), (long *)(lVar16 + (long)iVar6 * 8 + 0x48));
            }
          }
          else {
            iVar6 = *(int *)(param_1[0x3b] + 0x18);
            lVar7 = lVar16 + ((long)iVar6 + 8) * 8;
            FUN_009a0834((long *)(param_1), (uint)(iVar6), (long *)(lVar7 + 8));
            *(undefined8 *)(lVar16 + 0x68) = *(undefined8 *)(lVar7 + 8);
          }
          *(undefined4 *)(lVar16 + 0x34) = 0;
          if (3 < (int)param_1[0x38]) {
            if (*(int *)((long)param_1 + 0x21c) == 0) {
              if (*(int *)((long)param_1 + 0x224) == 0) {
                iVar6 = *(int *)(param_1[0x3c] + 0x14);
                FUN_0099fbe4((long *)(param_1), (int)(1), (uint)(iVar6), (long *)(lVar16 + (long)iVar6 * 8 + 0x48));
                *(undefined4 *)(lVar16 + 0x38) = 0;
              }
              else {
                *(undefined4 *)(lVar16 + 0x38) = 0;
              }
            }
            else {
              iVar6 = *(int *)(param_1[0x3c] + 0x18);
              lVar7 = lVar16 + ((long)iVar6 + 8) * 8;
              FUN_009a0834((long *)(param_1), (uint)(iVar6), (long *)(lVar7 + 8));
              *(undefined8 *)(lVar16 + 0x68) = *(undefined8 *)(lVar7 + 8);
              *(undefined4 *)(lVar16 + 0x38) = 0;
            }
          }
        }
      }
    }
  }
  else {
    if (iVar6 == 0) {
      *(void **)(lVar16 + 8) = lift_code_addr((const void *)FUN_009a1e48);
      goto LAB_009a19dc;
    }
    *(undefined1 **)(lVar16 + 8) = lift_code_addr(LAB_0099f72c);
LAB_009a1924:
    if (0 < iVar2) {
      lVar7 = lVar16 + ((long)*(int *)(param_1[0x39] + 0x18) + 8) * 8;
      FUN_009a0834((long *)(param_1), (uint)(*(int *)(param_1[0x39] + 0x18)), (long *)(lVar7 + 8));
      *(undefined8 *)(lVar16 + 0x68) = *(undefined8 *)(lVar7 + 8);
      goto LAB_009a1958;
    }
  }
  *(undefined4 *)(lVar16 + 0x28) = 0;
LAB_009a171c:
  *(undefined4 *)(lVar16 + 0x40) = *(undefined4 *)((long)param_1 + 0x174);
  *(undefined4 *)(lVar16 + 0x20) = 0;
  *(undefined8 *)(lVar16 + 0x18) = 0;
  *(undefined4 *)(lVar16 + 0x3c) = 0;
  return;
}


static lift_fn_register lift_reg_FUN_009a1404(0x8a1404UL, (void *)static_cast<void (*)(long *)>(&FUN_009a1404));
