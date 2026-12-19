#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00986284 @ 0x986284

/* WARNING: Type propagation algorithm not settling */

undefined8 FUN_00986284(long *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4) LIFT_C_LABEL("FUN_00986284");
undefined8 FUN_00986284(long *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  int iVar4;
  uint *puVar6;
  uint *puVar5;
  undefined8 *puVar7;
  uint uVar8;
  uint uVar9;
  long lVar10;
  long lVar11;
  undefined1 *puVar12;
  byte *pbVar13;
  uint *puVar14;
  byte *pbVar15;
  uint *puVar16;
  uint uVar17;
  long *plVar18;
  uint uVar19;
  
  plVar18 = (long *)param_1[5];
  lVar10 = plVar18[1];
  puVar12 = (undefined1 *)*plVar18;
  *(undefined4 *)(param_1 + 0x27) = param_2;
  *(undefined4 *)((long)param_1 + 0x13c) = param_3;
  *(undefined4 *)(param_1 + 0x28) = param_4;
  if (lVar10 == 0) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]));
    if (iVar4 == 0) {
      return 0;
    }
    puVar12 = (undefined1 *)*plVar18;
    lVar10 = plVar18[1];
  }
  uVar1 = *puVar12;
  if (lVar10 == 1) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
    if (iVar4 == 0) {
      return 0;
    }
    puVar12 = (undefined1 *)*plVar18;
    lVar10 = plVar18[1] + -1;
    uVar2 = *puVar12;
  }
  else {
    puVar12 = (undefined1 *)(puVar12 + 1);
    lVar10 = lVar10 + -2;
    uVar2 = *puVar12;
  }
  if (lVar10 == 0) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar15 = (byte *)*plVar18;
    lVar10 = plVar18[1];
    *(uint *)(param_1 + 0x25) = (uint)*pbVar15;
  }
  else {
    pbVar15 = (byte *)((long)puVar12 + 1);
    *(uint *)(param_1 + 0x25) = (uint)*pbVar15;
  }
  lVar10 = lVar10 + -1;
  if (lVar10 == 0) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar15 = (byte *)*plVar18;
    lVar10 = plVar18[1];
    iVar4 = (uint)*pbVar15 << 8;
    *(int *)((long)param_1 + 0x34) = iVar4;
  }
  else {
    pbVar15 = (byte *)((long)pbVar15 + 1);
    iVar4 = (uint)*pbVar15 << 8;
    *(int *)((long)param_1 + 0x34) = iVar4;
  }
  lVar10 = lVar10 + -1;
  if (lVar10 == 0) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar15 = (byte *)*plVar18;
    lVar10 = plVar18[1];
    *(uint *)((long)param_1 + 0x34) = (uint)*pbVar15 + *(int *)((long)param_1 + 0x34);
  }
  else {
    pbVar15 = (byte *)(pbVar15 + 1);
    *(uint *)((long)param_1 + 0x34) = (uint)*pbVar15 + iVar4;
  }
  lVar10 = lVar10 + -1;
  if (lVar10 == 0) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar15 = (byte *)*plVar18;
    lVar10 = plVar18[1];
    iVar4 = (uint)*pbVar15 << 8;
    *(int *)(param_1 + 6) = iVar4;
  }
  else {
    pbVar15 = (byte *)(pbVar15 + 1);
    iVar4 = (uint)*pbVar15 << 8;
    *(int *)(param_1 + 6) = iVar4;
  }
  lVar10 = lVar10 + -1;
  if (lVar10 == 0) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar15 = (byte *)*plVar18;
    lVar10 = plVar18[1];
    iVar4 = (int)param_1[6];
  }
  else {
    pbVar15 = (byte *)(pbVar15 + 1);
  }
  lVar10 = lVar10 + -1;
  pbVar13 = (byte *)(pbVar15 + 1);
  *(uint *)(param_1 + 6) = (uint)*pbVar15 + iVar4;
  if (lVar10 == 0) {
    iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
    if (iVar4 == 0) {
      return 0;
    }
    pbVar13 = (byte *)*plVar18;
    lVar10 = plVar18[1];
  }
  lVar11 = *param_1;
  lVar10 = lVar10 + -1;
  *(uint *)(param_1 + 7) = (uint)*pbVar13;
  pbVar13 = (byte *)(pbVar13 + 1);
  *(undefined4 *)(lVar11 + 0x2c) = *(undefined4 *)((long)param_1 + 0x23c);
  *(int *)(lVar11 + 0x30) = (int)param_1[6];
  *(undefined4 *)(lVar11 + 0x34) = *(undefined4 *)((long)param_1 + 0x34);
  *(int *)(lVar11 + 0x38) = (int)param_1[7];
  *(undefined4 *)(lVar11 + 0x28) = 0x66;
  lift_icall((void *)(lVar11 + 8), param_1,1);
  if (*(int *)(param_1[0x4d] + 0x1c) != 0) {
    puVar7 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar7 + 5) = 0x3d;
    lift_fcall((unsigned long)(*puVar7), param_1);
  }
  if (((*(int *)((long)param_1 + 0x34) == 0) || ((int)param_1[6] == 0)) ||
     (iVar4 = (int)param_1[7], iVar4 < 1)) {
    puVar7 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar7 + 5) = 0x21;
    lift_fcall((unsigned long)(*puVar7), param_1);
    iVar4 = (int)param_1[7];
  }
  if ((ulong)CONCAT11(uVar1,uVar2) - 8 != (long)(iVar4 * 3)) {
    puVar7 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar7 + 5) = 0xc;
    lift_fcall((unsigned long)(*puVar7), param_1);
    iVar4 = (int)param_1[7];
  }
  if (param_1[0x26] == 0) {
    lVar11 = lift_icall((void *)(param_1[1]), param_1,1,(long)iVar4 * 0x60);
    param_1[0x26] = lVar11;
    iVar4 = (int)param_1[7];
  }
  if (0 < iVar4) {
    uVar17 = 0xfffffffe;
    uVar19 = 0;
    do {
      if (lVar10 == 0) {
        iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
        if (iVar4 == 0) {
          return 0;
        }
        pbVar13 = (byte *)*plVar18;
        puVar14 = (uint *)param_1[0x26];
        lVar10 = plVar18[1] + -1;
        uVar9 = (uint)*pbVar13;
        if (0 < (int)uVar19) goto LAB_00986460;
LAB_00986640:
        puVar16 = (uint *)(puVar14);
LAB_009864a0:
        *puVar16 = uVar9;
        puVar16[1] = uVar19;
        if (lVar10 != 0) goto LAB_009864ac;
LAB_009865f8:
        iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
        if (iVar4 == 0) {
          return 0;
        }
        pbVar13 = (byte *)*plVar18;
        lVar10 = plVar18[1];
      }
      else {
        lVar10 = lVar10 + -1;
        uVar9 = (uint)*pbVar13;
        puVar14 = (uint *)param_1[0x26];
        if ((int)uVar19 < 1) goto LAB_00986640;
LAB_00986460:
        uVar8 = *puVar14;
        if (uVar8 != uVar9) {
          puVar5 = (uint *)(puVar14);
          do {
            puVar5 = (uint *)(puVar5 + 0x18);
            puVar16 = (uint *)(puVar14 + ((ulong)(uVar19 - 1) + 1) * 0x18);
            if (puVar5 == puVar14 + ((ulong)(uVar19 - 1) + 1) * 0x18) goto LAB_009864a0;
          } while (*puVar5 != uVar9);
        }
        puVar16 = (uint *)(puVar14 + 0x18);
        if (uVar19 != 1) {
          puVar5 = (uint *)(puVar16);
          do {
            puVar6 = (uint *)(puVar5 + 0x18);
            if ((int)uVar8 < (int)*puVar5) {
              uVar8 = *puVar5;
            }
            puVar5 = (uint *)(puVar6);
          } while (puVar6 != puVar14 + (ulong)uVar17 * 0x18 + 0x30);
          puVar16 = (uint *)(puVar16 + ((ulong)uVar17 + 1) * 0x18);
        }
        puVar16[1] = uVar19;
        *puVar16 = uVar8 + 1;
        if (lVar10 == 0) goto LAB_009865f8;
LAB_009864ac:
        pbVar13 = (byte *)(pbVar13 + 1);
      }
      bVar3 = *pbVar13;
      lVar10 = lVar10 + -1;
      puVar16[2] = (int)(uint)bVar3 >> 4;
      puVar16[3] = bVar3 & 0xf;
      if (lVar10 == 0) {
        iVar4 = lift_fcall((unsigned long)(plVar18[3]), param_1);
        if (iVar4 == 0) {
          return 0;
        }
        pbVar13 = (byte *)*plVar18;
        lVar10 = plVar18[1];
      }
      else {
        pbVar13 = (byte *)(pbVar13 + 1);
      }
      lVar11 = *param_1;
      lVar10 = lVar10 + -1;
      puVar16[4] = (uint)*pbVar13;
      uVar19 = uVar19 + 1;
      *(uint *)(lVar11 + 0x2c) = *puVar16;
      uVar17 = uVar17 + 1;
      pbVar13 = (byte *)(pbVar13 + 1);
      *(uint *)(lVar11 + 0x30) = puVar16[2];
      *(uint *)(lVar11 + 0x34) = puVar16[3];
      *(uint *)(lVar11 + 0x38) = puVar16[4];
      *(undefined4 *)(lVar11 + 0x28) = 0x67;
      lift_icall((void *)(lVar11 + 8), param_1);
    } while ((int)uVar19 < (int)param_1[7]);
  }
  *(undefined4 *)(param_1[0x4d] + 0x1c) = 1;
  *plVar18 = (long)pbVar13;
  plVar18[1] = lVar10;
  return 1;
}

static lift_fn_register lift_reg_FUN_00986284_886284(0x886284UL, (void *)static_cast<undefined8 (*)(long *, undefined4, undefined4, undefined4)>(&FUN_00986284));
