#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_0099f3fc(...) LIFT_C_LABEL("FUN_0099f3fc");
extern "C" ulong FUN_0099f594(long param_1,long param_2,int param_3,long param_4,int param_5) LIFT_C_LABEL("FUN_0099f594");
// FUN_0099f72c @ 0x99f72c

undefined8 FUN_0099f72c(long *param_1,long *param_2) LIFT_C_LABEL("FUN_0099f72c");
undefined8 FUN_0099f72c(long *param_1,long *param_2)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  short sVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  long lVar10;
  ulong uVar11;
  undefined8 *puVar12;
  int *piVar14;
  int *piVar13;
  undefined4 uVar15;
  uint uVar16;
  uint uVar17;
  long lVar18;
  ulong uVar19;
  long lVar20;
  code *pcVar21;
  long lVar22;
  undefined8 uVar23;
  uint uVar24;
  uint uVar25;
  long lVar26;
  int iStack_164;
  int iStack_148;
  undefined8 uStack_128;
  undefined8 uStack_120;
  long lStack_118;
  uint uStack_110;
  long *plStack_108;
  int aiStack_100 [64];
  
  lVar18 = param_1[0x4e];
  if (*(int *)((long)param_1 + 0x174) == 0) {
    iVar8 = *(int *)(lVar18 + 0x3c);
LAB_0099f76c:
    if (iVar8 != 0) goto LAB_0099f92c;
  }
  else {
    if (*(int *)(lVar18 + 0x40) != 0) {
      iVar8 = *(int *)(lVar18 + 0x3c);
      goto LAB_0099f76c;
    }
    lVar20 = param_1[0x4d];
    iVar1 = *(int *)(lVar18 + 0x20);
    iVar8 = iVar1 + 7;
    if (-1 < iVar1) {
      iVar8 = iVar1;
    }
    pcVar21 = (code *)(*(void **)(lVar20 + 0x10));
    *(int *)(lVar20 + 0x24) = *(int *)(lVar20 + 0x24) + (iVar8 >> 3);
    *(undefined4 *)(lVar18 + 0x20) = 0;
    iVar8 = lift_fcall((unsigned long)((unsigned long)pcVar21));
    if (iVar8 == 0) {
      return 0;
    }
    if (0 < (int)param_1[0x38]) {
      memset((void *)(lVar18 + 0x2c),0,((ulong)((int)param_1[0x38] - 1) + 1) * 4);
    }
    uVar15 = *(undefined4 *)((long)param_1 + 0x174);
    iVar8 = *(int *)((long)param_1 + 0x23c);
    *(undefined4 *)(lVar18 + 0x28) = 0;
    *(undefined4 *)(lVar18 + 0x40) = uVar15;
    if (iVar8 != 0) {
      iVar8 = *(int *)(lVar18 + 0x3c);
      goto LAB_0099f76c;
    }
    *(undefined4 *)(lVar18 + 0x3c) = 0;
  }
  iStack_148 = 0;
  iStack_164 = *(int *)(lVar18 + 0x28);
  uStack_128 = *(undefined8 *)param_1[5];
  uVar3 = 1 << (ulong)(*(uint *)(param_1 + 0x45) & 0x1f);
  uVar17 = -1 << (ulong)(*(uint *)(param_1 + 0x45) & 0x1f);
  lVar9 = param_1[0x46];
  uStack_120 = ((undefined8 *)param_1[5])[1];
  uVar19 = (ulong)*(uint *)(lVar18 + 0x20);
  lVar10 = *(long *)(lVar18 + 0x68);
  lVar26 = *param_2;
  iVar1 = (int)param_1[0x44];
  lVar20 = *(long *)(lVar18 + 0x18);
  iVar8 = *(int *)((long)param_1 + 0x21c);
  sVar4 = (short)uVar17;
  plStack_108 = (long *)(param_1);
  if (iStack_164 == 0) {
    do {
      if ((int)uVar19 < 8) {
        iVar7 = FUN_0099f3fc(&uStack_128,lVar20,uVar19,0);
        if (iVar7 == 0) goto LAB_0099faa4;
        uVar19 = (ulong)uStack_110;
        lVar20 = lStack_118;
        if (7 < (int)uStack_110) goto LAB_0099f7ec;
        uVar23 = 1;
LAB_0099fa58:
        uVar5 = (decltype(uVar5))FUN_0099f594((long)(&uStack_128), (long)(lVar20), (int)(uVar19), (long)(lVar10), (int)(uVar23));
        if ((int)uVar5 < 0) goto LAB_0099faa4;
        lVar20 = lStack_118;
        uVar16 = uStack_110;
      }
      else {
LAB_0099f7ec:
        uVar11 = lVar20 >> ((ulong)((int)uVar19 - 8) & 0x3f) & 0xff;
        iVar7 = *(int *)(lVar10 + (uVar11 + 0x48) * 4);
        if (iVar7 == 0) {
          uVar23 = 9;
          goto LAB_0099fa58;
        }
        uVar5 = (uint)*(byte *)(lVar10 + uVar11 + 0x520);
        uVar16 = (int)uVar19 - iVar7;
      }
      uVar19 = (ulong)uVar16;
      uVar25 = uVar5 & 0xf;
      uVar24 = (int)uVar5 >> 4;
      if ((uVar5 & 0xf) == 0) {
        if (uVar24 != 0xf) {
          iStack_164 = 1 << (ulong)(uVar24 & 0x1f);
          if (uVar24 != 0) {
            if ((int)uVar16 < (int)uVar24) {
              iVar7 = FUN_0099f3fc(&uStack_128,lVar20,uVar19,uVar24);
              if (iVar7 == 0) goto LAB_0099faa4;
              lVar20 = lStack_118;
              uVar16 = uStack_110;
            }
            uVar19 = (ulong)(uVar16 - uVar24);
            iStack_164 = iStack_164 +
                         (*(uint *)(&DAT_00a6af50 + (long)(int)uVar24 * 4) &
                         (uint)(lVar20 >> (uVar19 & 0x3f)));
          }
          uVar15 = (undefined4)uVar19;
          if (iStack_164 != 0) goto LAB_0099f9e0;
          break;
        }
      }
      else {
        if (uVar25 != 1) {
          lVar22 = *param_1;
          *(undefined4 *)(lVar22 + 0x28) = 0x79;
          lift_icall((void *)(lVar22 + 8), param_1,0xffffffff);
        }
        if ((int)uVar16 < 1) {
          iVar7 = FUN_0099f3fc(&uStack_128,lVar20,uVar19,1);
          if (iVar7 == 0) goto LAB_0099faa4;
          lVar20 = lStack_118;
          uVar16 = uStack_110;
        }
        uVar19 = (ulong)(uVar16 - 1);
        uVar25 = uVar3;
        if ((lVar20 >> (uVar19 & 0x3f) & 1U) == 0) {
          uVar25 = uVar17;
        }
      }
      piVar13 = (int *)(lVar9 + (long)iVar8 * 4);
      do {
        iVar7 = *piVar13;
        if (*(short *)(lVar26 + (long)iVar7 * 2) == 0) {
          uVar24 = uVar24 - 1;
          if (uVar24 == 0xffffffff) break;
        }
        else {
          uVar5 = (uint)uVar19;
          if ((int)(uint)uVar19 < 1) {
            iVar6 = FUN_0099f3fc(&uStack_128,lVar20,uVar19,1);
            if (iVar6 == 0) goto LAB_0099faa4;
            lVar20 = lStack_118;
            uVar5 = uStack_110;
          }
          uVar19 = (ulong)(uVar5 - 1);
          if ((lVar20 >> (uVar19 & 0x3f) & 1U) != 0) {
            sVar2 = *(short *)(lVar26 + (long)iVar7 * 2);
            if (((int)sVar2 & uVar3) == 0) {
              if (sVar2 < 0) {
                *(short *)(lVar26 + (long)iVar7 * 2) = sVar2 + sVar4;
              }
              else {
                *(short *)(lVar26 + (long)iVar7 * 2) = sVar2 + (short)uVar3;
              }
            }
          }
        }
        iVar8 = iVar8 + 1;
        piVar13 = (int *)(piVar13 + 1);
      } while (iVar8 <= iVar1);
      uVar15 = (undefined4)uVar19;
      if (uVar25 != 0) {
        iVar7 = *(int *)(lVar9 + (long)iVar8 * 4);
        aiStack_100[iStack_148] = iVar7;
        *(short *)(lVar26 + (long)iVar7 * 2) = (short)uVar25;
        iStack_148 = iStack_148 + 1;
      }
      iVar8 = iVar8 + 1;
      iStack_164 = 0;
    } while (iVar8 <= iVar1);
  }
  else {
LAB_0099f9e0:
    piVar13 = (int *)(lVar9 + (long)iVar8 * 4);
    do {
      iVar7 = *piVar13;
      if (*(short *)(lVar26 + (long)iVar7 * 2) != 0) {
        uVar17 = (uint)uVar19;
        if ((int)(uint)uVar19 < 1) {
          iVar6 = FUN_0099f3fc(&uStack_128,lVar20,uVar19,1);
          if (iVar6 == 0) {
LAB_0099faa4:
            if (iStack_148 != 0) {
              uVar3 = iStack_148 - 1;
              piVar13 = (int *)(aiStack_100 + (int)uVar3);
              do {
                piVar14 = (int *)(piVar13 + -1);
                *(undefined2 *)(lVar26 + (long)*piVar13 * 2) = 0;
                piVar13 = (int *)(piVar14);
              } while (piVar14 != aiStack_100 + ((long)(int)uVar3 - (ulong)uVar3) + -1);
            }
            return 0;
          }
          lVar20 = lStack_118;
          uVar17 = uStack_110;
        }
        uVar19 = (ulong)(uVar17 - 1);
        if ((lVar20 >> (uVar19 & 0x3f) & 1U) != 0) {
          sVar2 = *(short *)(lVar26 + (long)iVar7 * 2);
          if (((int)sVar2 & uVar3) == 0) {
            if (sVar2 < 0) {
              *(short *)(lVar26 + (long)iVar7 * 2) = sVar2 + sVar4;
            }
            else {
              *(short *)(lVar26 + (long)iVar7 * 2) = sVar2 + (short)uVar3;
            }
          }
        }
      }
      uVar15 = (undefined4)uVar19;
      iVar8 = iVar8 + 1;
      piVar13 = (int *)(piVar13 + 1);
    } while (iVar8 <= iVar1);
    iStack_164 = iStack_164 + -1;
  }
  puVar12 = (undefined8 *)param_1[5];
  puVar12[1] = (undefined8)(uStack_120);
  *puVar12 = (undefined8)(uStack_128);
  *(long *)(lVar18 + 0x18) = lVar20;
  *(undefined4 *)(lVar18 + 0x20) = uVar15;
  *(int *)(lVar18 + 0x28) = iStack_164;
LAB_0099f92c:
  *(int *)(lVar18 + 0x40) = *(int *)(lVar18 + 0x40) + -1;
  return 1;
}


static lift_fn_register lift_reg_FUN_0099f72c(0x89f72cUL, (void *)static_cast<undefined8 (*)(long *, long *)>(&FUN_0099f72c));
