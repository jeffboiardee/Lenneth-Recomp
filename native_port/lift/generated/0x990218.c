#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00990218 @ 0x990218

long FUN_00990218(long *param_1,long *param_2,uint param_3,uint param_4,int param_5) LIFT_C_LABEL("FUN_00990218");
long FUN_00990218(long *param_1,long *param_2,uint param_3,uint param_4,int param_5)

{
  uint uVar1;
  long lVar2;
  int iVar3;
  ulong uVar4;
  undefined8 *puVar5;
  uint uVar6;
  ulong uVar7;
  long lVar8;
  ulong uVar9;
  ulong uVar10;
  uint uVar11;
  ulong uVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  
  uVar1 = param_3 + param_4;
  if (((*(uint *)(param_2 + 1) < uVar1) || (*(uint *)(param_2 + 2) < param_4)) || (*param_2 == 0)) {
    puVar5 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar5 + 5) = 0x17;
    lift_fcall((unsigned long)(*puVar5), param_1);
  }
  uVar11 = *(uint *)((long)param_2 + 0x1c);
  if ((param_3 < uVar11) || (uVar11 + *(int *)((long)param_2 + 0x14) < uVar1)) {
    if (*(int *)((long)param_2 + 0x2c) == 0) {
      puVar5 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar5 + 5) = 0x47;
      lift_fcall((unsigned long)(*puVar5), param_1);
      uVar11 = *(uint *)((long)param_2 + 0x1c);
    }
    uVar12 = (ulong)uVar11;
    if ((int)param_2[5] == 0) {
      uVar4 = (ulong)*(uint *)((long)param_2 + 0x14);
      lVar13 = (ulong)*(uint *)((long)param_2 + 0xc) << 7;
      uVar7 = (ulong)*(uint *)(param_2 + 4);
    }
    else {
      uVar4 = (ulong)*(uint *)((long)param_2 + 0x14);
      lVar13 = (ulong)*(uint *)((long)param_2 + 0xc) * 0x80;
      uVar7 = (ulong)*(uint *)(param_2 + 4);
      if (uVar4 != 0) {
        uVar10 = (ulong)*(uint *)(param_2 + 3);
        if (uVar4 < *(uint *)(param_2 + 3)) {
          uVar10 = uVar4;
        }
        if ((long)(uVar7 - uVar12) < (long)uVar10) {
          uVar10 = uVar7 - uVar12;
        }
        if ((long)(*(uint *)(param_2 + 1) - uVar12) < (long)uVar10) {
          uVar10 = *(uint *)(param_2 + 1) - uVar12;
        }
        if (0 < (long)uVar10) {
          lVar14 = 0;
          lVar15 = lVar13 * uVar12;
          do {
            lVar8 = lVar13 * uVar10;
            lift_fcall((unsigned long)(param_2[8]), param_1,param_2 + 7,*(undefined8 *)(*param_2 + lVar14 * 8),lVar15)
            ;
            uVar12 = (ulong)*(uint *)(param_2 + 3);
            uVar4 = (ulong)*(uint *)((long)param_2 + 0x14);
            lVar14 = lVar14 + uVar12;
            if ((long)uVar4 <= lVar14) {
              uVar11 = *(uint *)((long)param_2 + 0x1c);
              uVar7 = (ulong)*(uint *)(param_2 + 4);
              lVar13 = (ulong)*(uint *)((long)param_2 + 0xc) << 7;
              goto LAB_00990558;
            }
            uVar7 = (ulong)*(uint *)(param_2 + 4);
            uVar10 = uVar4 - lVar14;
            if ((long)uVar12 < (long)(uVar4 - lVar14)) {
              uVar10 = uVar12;
            }
            uVar11 = *(uint *)((long)param_2 + 0x1c);
            uVar12 = uVar7 - (lVar14 + (ulong)uVar11);
            uVar9 = (ulong)*(uint *)(param_2 + 1) - (lVar14 + (ulong)uVar11);
            if ((long)uVar12 < (long)uVar10) {
              uVar10 = uVar12;
            }
            if ((long)uVar9 < (long)uVar10) {
              uVar10 = uVar9;
            }
            lVar15 = lVar15 + lVar8;
          } while (0 < (long)uVar10);
          *(undefined4 *)(param_2 + 5) = 0;
          lVar13 = (ulong)*(uint *)((long)param_2 + 0xc) << 7;
          goto LAB_009902b4;
        }
      }
LAB_00990558:
      *(undefined4 *)(param_2 + 5) = 0;
    }
LAB_009902b4:
    uVar6 = (uint)uVar7;
    if (uVar11 < param_3) {
      *(uint *)((long)param_2 + 0x1c) = param_3;
      uVar12 = (ulong)param_3;
    }
    else {
      uVar12 = uVar1 - uVar4;
      if ((long)uVar12 < 0) {
        uVar12 = 0;
      }
      *(int *)((long)param_2 + 0x1c) = (int)uVar12;
    }
    uVar12 = uVar12 & 0xffffffff;
    if (uVar4 != 0) {
      if (*(uint *)(param_2 + 3) < uVar4) {
        uVar4 = (ulong)*(uint *)(param_2 + 3);
      }
      if ((long)(uVar7 - uVar12) < (long)uVar4) {
        uVar4 = uVar7 - uVar12;
      }
      if ((long)(*(uint *)(param_2 + 1) - uVar12) < (long)uVar4) {
        uVar4 = *(uint *)(param_2 + 1) - uVar12;
      }
      if (0 < (long)uVar4) {
        lVar14 = 0;
        lVar15 = uVar12 * lVar13;
        do {
          lVar8 = uVar4 * lVar13;
          lift_fcall((unsigned long)(param_2[7]), param_1,param_2 + 7,*(undefined8 *)(*param_2 + lVar14 * 8),lVar15);
          uVar12 = (ulong)*(uint *)(param_2 + 3);
          lVar14 = lVar14 + uVar12;
          uVar6 = *(uint *)(param_2 + 4);
          uVar4 = (ulong)*(uint *)((long)param_2 + 0x14) - lVar14;
          if ((long)(ulong)*(uint *)((long)param_2 + 0x14) <= lVar14) break;
          if ((long)uVar12 < (long)uVar4) {
            uVar4 = uVar12;
          }
          lVar2 = (ulong)*(uint *)((long)param_2 + 0x1c) + lVar14;
          uVar12 = (ulong)uVar6 - lVar2;
          uVar7 = (ulong)*(uint *)(param_2 + 1) - lVar2;
          if ((long)uVar12 < (long)uVar4) {
            uVar4 = uVar12;
          }
          if ((long)uVar7 < (long)uVar4) {
            uVar4 = uVar7;
          }
          lVar15 = lVar15 + lVar8;
        } while (0 < (long)uVar4);
      }
    }
  }
  else {
    uVar6 = *(uint *)(param_2 + 4);
  }
  if (uVar6 < uVar1) {
    if (uVar6 < param_3) {
      uVar6 = param_3;
      if (param_5 != 0) {
        puVar5 = (undefined8 *)*param_1;
        *(undefined4 *)(puVar5 + 5) = 0x17;
        lift_fcall((unsigned long)(*puVar5), param_1);
        goto LAB_00990464;
      }
LAB_009903a8:
      if (*(int *)((long)param_2 + 0x24) == 0) {
        puVar5 = (undefined8 *)*param_1;
        *(undefined4 *)(puVar5 + 5) = 0x17;
        lift_fcall((unsigned long)(*puVar5), param_1);
        iVar3 = *(int *)((long)param_2 + 0x1c);
        goto LAB_00990418;
      }
LAB_009903b0:
      iVar3 = *(int *)((long)param_2 + 0x1c);
      uVar11 = *(uint *)((long)param_2 + 0xc);
      uVar6 = uVar6 - iVar3;
      if (uVar6 < uVar1 - iVar3) {
        lVar13 = (ulong)uVar6 << 3;
        do {
          puVar5 = (undefined8 *)(*param_2 + lVar13);
          lVar13 = lVar13 + 8;
          memset((void *)*puVar5,0,(ulong)uVar11 << 7);
        } while (lVar13 != ((ulong)uVar6 + 1 + (ulong)(((uVar1 - iVar3) - 1) - uVar6)) * 8);
        goto LAB_00990408;
      }
      goto LAB_0099040c;
    }
    if (param_5 == 0) goto LAB_009903a8;
LAB_00990464:
    *(uint *)(param_2 + 4) = uVar1;
    if (*(int *)((long)param_2 + 0x24) != 0) goto LAB_009903b0;
    iVar3 = *(int *)((long)param_2 + 0x1c);
  }
  else {
LAB_00990408:
    iVar3 = *(int *)((long)param_2 + 0x1c);
LAB_0099040c:
    if (param_5 == 0) goto LAB_00990418;
  }
  *(undefined4 *)(param_2 + 5) = 1;
LAB_00990418:
  return *param_2 + (ulong)(param_3 - iVar3) * 8;
}


static lift_fn_register lift_reg_FUN_00990218(0x890218UL, (void *)static_cast<long (*)(long *, long *, uint, uint, int)>(&FUN_00990218));
