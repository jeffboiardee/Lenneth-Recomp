#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" bool FUN_00950b10(int *param_1,int *param_2,int param_3) LIFT_C_LABEL("FUN_00950b10");
// png_colorspace_set_chromaticities @ 0x9546a8

bool lift_c_png_colorspace_set_chromaticities(undefined8 param_1,long param_2,uint *param_3,int param_4) LIFT_C_LABEL("png_colorspace_set_chromaticities");
bool lift_c_png_colorspace_set_chromaticities(undefined8 param_1,long param_2,uint *param_3,int param_4)

{
  bool bVar1;
  undefined8 uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  ushort uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int iStack_24;
  int local_20;
  int local_1c;
  int local_18;
  int iStack_14;
  int local_10;
  int local_c;
  int local_8 [2];
  
  if ((((((100000 < *param_3) || (uVar3 = param_3[1], (int)uVar3 < 0)) ||
        ((int)(100000 - *param_3) < (int)uVar3)) ||
       ((uVar4 = param_3[2], 100000 < uVar4 || ((int)param_3[3] < 0)))) ||
      ((int)(100000 - uVar4) < (int)param_3[3])) ||
     (((uVar5 = param_3[4], 100000 < uVar5 || (uVar6 = param_3[5], (int)uVar6 < 0)) ||
      (((int)(100000 - uVar5) < (int)uVar6 ||
       (((100000 < param_3[6] || ((int)param_3[7] < 0)) ||
        ((int)(100000 - param_3[6]) < (int)param_3[7])))))))) goto LAB_00954cbc;
  iVar9 = png_muldiv(&local_4c,uVar4 - uVar5,uVar3 - uVar6,7);
  if (iVar9 != 0) {
    iVar10 = png_muldiv(&local_48,param_3[3] - param_3[5],*param_3 - param_3[4],7);
    iVar11 = local_48;
    iVar9 = local_4c;
    if (((iVar10 != 0) &&
        (iVar10 = png_muldiv(&local_4c,param_3[2] - param_3[4],param_3[7] - param_3[5],7),
        iVar10 != 0)) &&
       (iVar10 = png_muldiv(&local_48,param_3[3] - param_3[5],param_3[6] - param_3[4],7),
       iVar10 != 0)) {
      iVar10 = png_muldiv(&local_54,param_3[7],iVar9 - iVar11,local_4c - local_48);
      if ((iVar10 != 0) && ((int)param_3[7] < local_54)) {
        iVar10 = png_muldiv(&local_4c,param_3[1] - param_3[5],param_3[6] - param_3[4],7);
        if ((iVar10 == 0) ||
           (iVar10 = png_muldiv(&local_48,*param_3 - param_3[4],param_3[7] - param_3[5],7),
           iVar10 == 0)) goto LAB_009547b0;
        iVar9 = png_muldiv(&local_50,param_3[7],iVar9 - iVar11,local_4c - local_48);
        if ((iVar9 != 0) && ((int)param_3[7] < local_50)) {
          iVar11 = png_reciprocal();
          iVar10 = png_reciprocal(local_54);
          iVar9 = png_reciprocal(local_50);
          iVar9 = (iVar11 - iVar10) - iVar9;
          if (((0 < iVar9) &&
              (((iVar11 = png_muldiv(&local_28,*param_3,100000,local_54), iVar11 != 0 &&
                (iVar11 = png_muldiv(&iStack_24,param_3[1],100000,local_54), iVar11 != 0)) &&
               (iVar11 = png_muldiv(&local_20,(100000 - *param_3) - param_3[1],100000,local_54),
               iVar11 != 0)))) &&
             ((((iVar11 = png_muldiv(&local_1c,param_3[2],100000,local_50), iVar11 != 0 &&
                (iVar11 = png_muldiv(&local_18,param_3[3],100000,local_50), iVar11 != 0)) &&
               ((iVar11 = png_muldiv(&iStack_14,(100000 - param_3[2]) - param_3[3],100000,local_50),
                iVar11 != 0 &&
                ((iVar11 = png_muldiv(&local_10,param_3[4],iVar9,100000), iVar11 != 0 &&
                 (iVar11 = png_muldiv(&local_c,param_3[5],iVar9,100000), iVar11 != 0)))))) &&
              (iVar9 = png_muldiv(local_8,(100000 - param_3[4]) - param_3[5],iVar9,100000),
              iVar9 != 0)))) {
            iVar9 = local_28 + iStack_24 + local_20;
            iVar11 = png_muldiv(&local_48,local_28,100000,iVar9);
            if ((iVar11 != 0) &&
               (iVar12 = png_muldiv(&local_44,iStack_24,100000,iVar9), iVar10 = iStack_24,
               iVar11 = local_28, iVar12 != 0)) {
              iVar12 = local_1c + local_18 + iStack_14;
              iVar13 = png_muldiv(&local_40,local_1c,100000,iVar12);
              if ((iVar13 != 0) &&
                 (iVar14 = png_muldiv(&local_3c,local_18,100000,iVar12), iVar8 = local_18,
                 iVar13 = local_1c, iVar14 != 0)) {
                iVar14 = local_10 + local_c + local_8[0];
                iVar15 = png_muldiv(&local_38,local_10,100000);
                if ((iVar15 != 0) &&
                   (iVar16 = png_muldiv(&local_34,local_c,100000,iVar14), iVar15 = local_c,
                   iVar16 != 0)) {
                  iVar14 = iVar9 + iVar12 + iVar14;
                  iVar9 = png_muldiv(&local_30,iVar11 + iVar13 + local_10,100000,iVar14);
                  if ((iVar9 != 0) &&
                     (((((((iVar9 = png_muldiv(&local_2c,iVar10 + iVar8 + iVar15,100000,iVar14),
                           iVar9 != 0 && (local_30 + -5 <= (int)param_3[6])) &&
                          ((int)param_3[6] <= local_30 + 5)) &&
                         ((local_2c + -5 <= (int)param_3[7] && ((int)param_3[7] <= local_2c + 5))))
                        && ((local_48 + -5 <= (int)*param_3 &&
                            (((int)*param_3 <= local_48 + 5 && (local_44 + -5 <= (int)param_3[1]))))
                           )) && ((int)param_3[1] <= local_44 + 5)) &&
                      ((((local_40 + -5 <= (int)param_3[2] && ((int)param_3[2] <= local_40 + 5)) &&
                        (local_3c + -5 <= (int)param_3[3])) &&
                       ((((int)param_3[3] <= local_3c + 5 && (local_38 + -5 <= (int)param_3[4])) &&
                        (((int)param_3[4] <= local_38 + 5 && (local_34 + -5 <= (int)param_3[5]))))))
                      )))) {
                    bVar1 = local_34 + 5 < (int)param_3[5];
                    if (!bVar1) {
                      uVar7 = *(ushort *)(param_2 + 0x4a);
                      if ((short)uVar7 < 0) {
                        return bVar1;
                      }
                      if ((param_4 < 2) && ((uVar7 >> 1 & 1) != 0)) {
                        iVar9 = FUN_00950b10((int *)(param_3), (int *)((undefined8 *)(param_2 + 4)), (int)(100));
                        if (iVar9 == 0) {
                          *(ushort *)(param_2 + 0x4a) = uVar7 | 0x8000;
                          png_benign_error(param_1,"inconsistent chromaticities");
                          return false;
                        }
                        if (param_4 == 0) {
                          return true;
                        }
                      }
                      uVar2 = *(undefined8 *)(param_3 + 2);
                      *(undefined8 *)(param_2 + 4) = *(undefined8 *)param_3;
                      *(undefined8 *)(param_2 + 0xc) = uVar2;
                      uVar2 = *(undefined8 *)(param_3 + 6);
                      *(undefined8 *)(param_2 + 0x14) = *(undefined8 *)(param_3 + 4);
                      *(undefined8 *)(param_2 + 0x1c) = uVar2;
                      uVar3 = param_3[6];
                      *(ulong *)(param_2 + 0x24) = CONCAT44(iStack_24,local_28);
                      *(ulong *)(param_2 + 0x2c) = CONCAT44(local_1c,local_20);
                      *(int *)(param_2 + 0x44) = local_8[0];
                      *(ulong *)(param_2 + 0x34) = CONCAT44(iStack_14,local_18);
                      *(ulong *)(param_2 + 0x3c) = CONCAT44(local_c,local_10);
                      *(ushort *)(param_2 + 0x4a) = uVar7 | 2;
                      if ((((uVar3 - 0x763e < 0x7d1) && (param_3[7] - 0x7c9c < 0x7d1)) &&
                          (*param_3 - 63000 < 0x7d1)) &&
                         (((param_3[1] - 32000 < 0x7d1 && (param_3[2] - 29000 < 0x7d1)) &&
                          ((param_3[3] - 59000 < 0x7d1 &&
                           ((param_3[4] - 14000 < 0x7d1 && (param_3[5] - 5000 < 0x7d1)))))))) {
                        *(ushort *)(param_2 + 0x4a) = uVar7 | 0x42;
                        return (bool)2;
                      }
                      *(ushort *)(param_2 + 0x4a) = uVar7 & 0xffbf | 2;
                      return (bool)2;
                    }
                    if (!bVar1) goto LAB_009547b0;
                  }
                }
              }
            }
          }
        }
      }
LAB_00954cbc:
      *(ushort *)(param_2 + 0x4a) = *(ushort *)(param_2 + 0x4a) | 0x8000;
      png_benign_error(param_1,"invalid chromaticities");
      return false;
    }
  }
LAB_009547b0:
  *(ushort *)(param_2 + 0x4a) = *(ushort *)(param_2 + 0x4a) | 0x8000;
                    /* WARNING: Subroutine does not return */
  png_error(param_1,"internal error checking chromaticities");
}

static lift_fn_register lift_reg_lift_c_png_colorspace_set_chromaticities_8546a8(0x8546a8UL, (void *)static_cast<bool (*)(undefined8, long, uint *, int)>(&lift_c_png_colorspace_set_chromaticities));
