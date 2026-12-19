#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00954fc0 @ 0x954fc0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00954fc0(undefined8 param_1,long *param_2,int param_3,int param_4) LIFT_C_LABEL("FUN_00954fc0");
void FUN_00954fc0(undefined8 param_1,long *param_2,int param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  short sVar4;
  int iVar5;
  lift_vreg auVar6;
  lift_vreg auVar7;
  double dVar8;
  double dVar9;
  int iVar10;
  uint uVar11;
  long lVar12;
  short *psVar13;
  ulong uVar14;
  short *psVar15;
  uint uVar16;
  uint uVar17;
  int iVar18;
  int iVar19;
  long lVar20;
  long lVar21;
  double dVar22;
  lift_vreg auVar23;
  lift_vreg auVar24;
  lift_vreg auVar25;
  int iVar26;
  int iVar27;
  int iVar28;
  int iVar29;
  lift_vreg auVar30;
  
  uVar3 = 8 - param_3;
  uVar2 = (1 << (ulong)(0x10U - param_3 & 0x1f)) - 1;
  uVar1 = 1 << (ulong)(uVar3 & 0x1f);
  lVar12 = (decltype(lVar12))png_calloc(param_1,(ulong)uVar1 << 3);
  *param_2 = lVar12;
  dVar9 = (decltype(dVar9))lift_load(&DAT_00955398, 0, 8);
  dVar8 = (decltype(dVar8))lift_load(&DAT_00955390, 0, 8);
  if (uVar1 != 0) {
    LIFT_LANE(auVar23, 0, 8) = CONCAT44(uVar3,uVar3);
    LIFT_LANE(auVar23, 8, 4) = uVar3;
    LIFT_LANE(auVar23, 12, 4) = uVar3;
    lVar20 = 0;
    do {
      while( true ) {
        iVar5 = (int)lVar20;
        psVar13 = (short *)png_malloc(param_1,0x200);
        *(short **)(lVar12 + lVar20 * 8) = psVar13;
        iVar10 = png_gamma_significant(param_4);
        if (iVar10 == 0) break;
        lVar21 = 0;
        do {
          dVar22 = pow((double)(uint)(((int)lVar21 << (ulong)(uVar3 & 0x1f)) + iVar5) *
                       (1.0 / (double)(int)uVar2),(double)param_4 * dVar8);
          psVar13[lVar21] = (short)(int)(dVar9 * dVar22 + 0.5);
          lVar21 = lVar21 + 1;
        } while (lVar21 != 0x100);
joined_r0x00955324:
        lVar20 = lVar20 + 1;
        if (uVar1 <= iVar5 + 1U) {
          return;
        }
      }
      if (param_3 != 0) {
        lVar21 = 0;
        do {
          sVar4 = 0;
          if (uVar2 != 0) {
            sVar4 = (short)((uint)((1 << (ulong)(0xfU - param_3 & 0x1f)) +
                                  (((int)lVar21 << (ulong)(uVar3 & 0x1f)) + iVar5) * 0xffff) / uVar2
                           );
          }
          psVar13[lVar21] = sVar4;
          lVar21 = lVar21 + 1;
        } while (lVar21 != 0x100);
        goto joined_r0x00955324;
      }
      uVar14 = -((ulong)psVar13 >> 1 & 7);
      uVar17 = (uint)uVar14 & 7;
      sVar4 = (short)lVar20;
      if ((uVar14 & 7) == 0) {
        uVar17 = 0x20;
        iVar18 = 0x100;
        iVar10 = 0x100;
        uVar14 = 0;
        iVar19 = 0x100;
        uVar16 = 0;
      }
      else {
        *psVar13 = sVar4;
        uVar16 = uVar17;
        if (uVar17 == 1) {
          iVar19 = 0xff;
        }
        else {
          psVar13[1] = sVar4 + 0x100;
          if (uVar17 == 2) {
            iVar19 = 0xfe;
          }
          else {
            psVar13[2] = sVar4 + 0x200;
            if (uVar17 == 3) {
              iVar19 = 0xfd;
            }
            else {
              psVar13[3] = sVar4 + 0x300;
              if (uVar17 == 4) {
                iVar19 = 0xfc;
              }
              else {
                psVar13[4] = sVar4 + 0x400;
                if (uVar17 == 5) {
                  iVar19 = 0xfb;
                }
                else {
                  psVar13[5] = sVar4 + 0x500;
                  if (uVar17 == 7) {
                    iVar19 = 0xf9;
                    psVar13[6] = sVar4 + 0x600;
                  }
                  else {
                    iVar19 = 0xfa;
                    uVar16 = 6;
                  }
                }
              }
            }
          }
        }
        uVar14 = (ulong)uVar17;
        iVar10 = 0x100 - uVar17;
        iVar18 = 0xf8;
        uVar17 = 0x1f;
      }
      uVar11 = 0;
      LIFT_LANE(auVar7, 8, 8) = LIFT_LANE(auVar23, 8, 8);
      LIFT_LANE(auVar7, 0, 8) = LIFT_LANE(auVar23, 0, 8);
      LIFT_LANE(auVar6, 8, 8) = LIFT_LANE(auVar23, 8, 8);
      LIFT_LANE(auVar6, 0, 8) = LIFT_LANE(auVar23, 0, 8);
      iVar26 = uVar16 + *(int *)_DAT_009553a0;
      iVar27 = uVar16 + (int)(*(ulong *)_DAT_009553a0 >> 0x20);
      iVar28 = uVar16 + *(int *)_UNK_009553a8;
      iVar29 = uVar16 + (int)(*(ulong *)_UNK_009553a8 >> 0x20);
      psVar15 = (short *)(psVar13 + uVar14);
      do {
        uVar11 = uVar11 + 1;
        LIFT_LANE(auVar25, 4, 4) = iVar27;
        LIFT_LANE(auVar25, 0, 4) = iVar26;
        LIFT_LANE(auVar25, 8, 4) = iVar28;
        LIFT_LANE(auVar25, 12, 4) = iVar29;
        auVar30 = NEON_sshl(auVar25,auVar6,4);
        LIFT_LANE(auVar24, 0, 4) = iVar26 + 4;
        LIFT_LANE(auVar24, 4, 4) = iVar27 + 4;
        LIFT_LANE(auVar24, 8, 4) = iVar28 + 4;
        LIFT_LANE(auVar24, 12, 4) = iVar29 + 4;
        iVar26 = iVar26 + 8;
        iVar27 = iVar27 + 8;
        iVar28 = iVar28 + 8;
        iVar29 = iVar29 + 8;
        auVar25 = NEON_sshl(auVar24,auVar7,4);
        *(ulong *)(psVar15 + 4) =
             CONCAT26(LIFT_LANE(auVar25, 12, 2) + sVar4,
                      CONCAT24(LIFT_LANE(auVar25, 8, 2) + sVar4,
                               CONCAT22(LIFT_LANE(auVar25, 4, 2) + sVar4,LIFT_LANE(auVar25, 0, 2) + sVar4)));
        *(ulong *)psVar15 =
             CONCAT26(LIFT_LANE(auVar30, 12, 2) + sVar4,
                      CONCAT24(LIFT_LANE(auVar30, 8, 2) + sVar4,
                               CONCAT22(LIFT_LANE(auVar30, 4, 2) + sVar4,LIFT_LANE(auVar30, 0, 2) + sVar4)));
        psVar15 = (short *)(psVar15 + 8);
      } while (uVar11 < uVar17);
      uVar16 = uVar16 + iVar18;
      iVar19 = iVar19 - iVar18;
      if (iVar10 == iVar18) goto joined_r0x00955324;
      psVar13[uVar16] = (short)uVar16 * 0x100 + sVar4;
      if (iVar19 == 1) goto joined_r0x00955324;
      psVar13[uVar16 + 1] = (short)(uVar16 + 1) * 0x100 + sVar4;
      if (iVar19 == 2) goto joined_r0x00955324;
      psVar13[uVar16 + 2] = (short)(uVar16 + 2) * 0x100 + sVar4;
      if (iVar19 == 3) goto joined_r0x00955324;
      psVar13[uVar16 + 3] = (short)(uVar16 + 3) * 0x100 + sVar4;
      if (iVar19 == 4) goto joined_r0x00955324;
      psVar13[uVar16 + 4] = (short)(uVar16 + 4) * 0x100 + sVar4;
      if (iVar19 == 5) goto joined_r0x00955324;
      psVar13[uVar16 + 5] = (short)(uVar16 + 5) * 0x100 + sVar4;
      if (iVar19 == 6) goto joined_r0x00955324;
      lVar20 = lVar20 + 1;
      psVar13[uVar16 + 6] = (short)(uVar16 + 6) * 0x100 + sVar4;
    } while ((uint)lVar20 < 0x100);
  }
  return;
}


static lift_fn_register lift_reg_FUN_00954fc0(0x854fc0UL, (void *)static_cast<void (*)(undefined8, long *, int, int)>(&FUN_00954fc0));
