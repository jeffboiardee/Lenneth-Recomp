#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_init_read_transformations @ 0x962608

void lift_c_png_init_read_transformations(long param_1) LIFT_C_LABEL("png_init_read_transformations");
void lift_c_png_init_read_transformations(long param_1)

{
  byte *pbVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  bool bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  undefined2 uVar12;
  int iVar13;
  int iVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  uint uVar17;
  uint uVar18;
  byte *pbVar19;
  byte *pbVar20;
  long lVar21;
  long lVar22;
  short sVar23;
  uint uVar24;
  uint uVar25;
  short sVar26;
  uint uVar27;
  undefined8 uVar28;
  undefined4 local_4;
  
  iVar13 = *(int *)(param_1 + 0x510);
  if (iVar13 == 0) {
    if (*(int *)(param_1 + 0x2ec) == 0) {
      *(undefined4 *)(param_1 + 0x2ec) = 100000;
      uVar15 = 100000;
      *(undefined4 *)(param_1 + 0x510) = 100000;
    }
    else {
      uVar15 = (decltype(uVar15))png_reciprocal();
      *(undefined4 *)(param_1 + 0x510) = uVar15;
      uVar15 = *(undefined4 *)(param_1 + 0x2ec);
    }
LAB_009627cc:
    *(ushort *)(param_1 + 0x55a) = *(ushort *)(param_1 + 0x55a) | 1;
LAB_009627d8:
    uVar24 = *(uint *)(param_1 + 0x16c);
    uVar18 = uVar24 & 0xffffdfff;
    *(uint *)(param_1 + 0x16c) = uVar18;
    if ((uVar24 & 0x40080) == 0x40000) goto LAB_0096267c;
LAB_009627f8:
    iVar13 = png_gamma_significant(uVar15);
    if (iVar13 != 0) goto LAB_00962804;
LAB_009626a8:
    uVar24 = *(uint *)(param_1 + 0x16c);
    uVar18 = uVar24 & 0xff7fffff;
    *(uint *)(param_1 + 0x16c) = uVar18;
    *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) & 0xffffdfff;
    if ((uVar24 & 0x600000) == 0) goto LAB_009626c8;
LAB_00962810:
    png_colorspace_set_rgb_coefficients(param_1);
    uVar18 = *(uint *)(param_1 + 0x16c);
    if ((uVar18 >> 8 & 1) == 0) goto LAB_00962820;
LAB_009626cc:
    uVar24 = (uint)*(byte *)(param_1 + 0x2af);
    if ((*(byte *)(param_1 + 0x2af) >> 1 & 1) == 0) {
      *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 0x800;
    }
LAB_009626e0:
    uVar25 = (uint)*(ushort *)(param_1 + 0x2a8);
    uVar17 = uVar25;
    if (uVar24 != 3) goto LAB_009626ec;
LAB_00962850:
    if (uVar17 == 0) {
      *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) & 0xffffdfff;
LAB_00962cb8:
      uVar27 = uVar18 & 0xff7ffe7f;
      *(uint *)(param_1 + 0x16c) = uVar27;
    }
    else {
      lVar21 = 0;
      bVar8 = false;
      do {
        cVar2 = *(char *)(*(long *)(param_1 + 0x330) + lVar21);
        if (cVar2 != -1) {
          uVar27 = uVar18;
          if (cVar2 != '\0') goto LAB_00962cc8;
          bVar8 = true;
        }
        lVar21 = lVar21 + 1;
      } while ((int)lVar21 < (int)uVar17);
      uVar27 = uVar18 & 0xff7fffff;
      *(uint *)(param_1 + 0x16c) = uVar27;
      *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) & 0xffffdfff;
      if (!bVar8) goto LAB_00962cb8;
    }
LAB_00962cc8:
    uVar18 = *(uint *)(param_1 + 0x16c);
    if ((uVar18 & 0x1100) == 0x1100) {
      lVar22 = (ulong)*(byte *)(param_1 + 0x2c0) * 3;
      lVar21 = *(long *)(param_1 + 0x298) + lVar22;
      *(ushort *)(param_1 + 0x2c2) = (ushort)*(byte *)(*(long *)(param_1 + 0x298) + lVar22);
      *(ushort *)(param_1 + 0x2c4) = (ushort)*(byte *)(lVar21 + 1);
      *(ushort *)(param_1 + 0x2c6) = (ushort)*(byte *)(lVar21 + 2);
      if ((((uVar27 >> 0x13 & 1) != 0) && ((uVar27 >> 0x19 & 1) == 0)) && (uVar17 != 0)) {
        lVar21 = 0;
        do {
          *(byte *)(*(long *)(param_1 + 0x330) + lVar21) =
               ~*(byte *)(*(long *)(param_1 + 0x330) + lVar21);
          lVar21 = lVar21 + 1;
        } while ((int)lVar21 < (int)uVar17);
        uVar27 = *(uint *)(param_1 + 0x16c);
        uVar18 = uVar27;
      }
    }
  }
  else {
    if (*(int *)(param_1 + 0x2ec) == 0) {
      uVar15 = (decltype(uVar15))png_reciprocal(iVar13);
      *(undefined4 *)(param_1 + 0x2ec) = uVar15;
      goto LAB_009627cc;
    }
    iVar13 = png_muldiv(&local_4,iVar13,*(int *)(param_1 + 0x2ec),100000);
    if (iVar13 != 0) {
      iVar13 = png_gamma_significant(local_4);
      *(ushort *)(param_1 + 0x55a) = *(ushort *)(param_1 + 0x55a) | 1;
      if (iVar13 != 0) goto LAB_00962658;
      uVar15 = *(undefined4 *)(param_1 + 0x2ec);
      goto LAB_009627d8;
    }
    *(ushort *)(param_1 + 0x55a) = *(ushort *)(param_1 + 0x55a) | 1;
LAB_00962658:
    uVar24 = *(uint *)(param_1 + 0x16c);
    uVar15 = *(undefined4 *)(param_1 + 0x2ec);
    uVar18 = uVar24 | 0x2000;
    *(uint *)(param_1 + 0x16c) = uVar18;
    if ((uVar24 & 0x40080) != 0x40000) goto LAB_009627f8;
LAB_0096267c:
    *(undefined2 *)(param_1 + 0x2a8) = 0;
    *(uint *)(param_1 + 0x16c) = uVar18 & 0xfd7ffeff;
    *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) & 0xffffdfff;
    iVar13 = png_gamma_significant(uVar15);
    if (iVar13 == 0) goto LAB_009626a8;
LAB_00962804:
    uVar18 = *(uint *)(param_1 + 0x16c);
    if ((uVar18 & 0x600000) != 0) goto LAB_00962810;
LAB_009626c8:
    if ((uVar18 >> 8 & 1) != 0) goto LAB_009626cc;
LAB_00962820:
    if ((((uVar18 & 0x4080) == 0x4080) &&
        (*(short *)(param_1 + 0x2c4) == *(short *)(param_1 + 0x2c2))) &&
       (*(short *)(param_1 + 0x2c6) == *(short *)(param_1 + 0x2c4))) {
      uVar24 = (uint)*(byte *)(param_1 + 0x2af);
      *(short *)(param_1 + 0x2c8) = *(short *)(param_1 + 0x2c6);
      *(uint *)(param_1 + 0x164) = *(uint *)(param_1 + 0x164) | 0x800;
      goto LAB_009626e0;
    }
    uVar24 = (uint)*(byte *)(param_1 + 0x2af);
    uVar17 = (uint)*(ushort *)(param_1 + 0x2a8);
    uVar25 = (uint)*(ushort *)(param_1 + 0x2a8);
    if (uVar24 == 3) goto LAB_00962850;
LAB_009626ec:
    uVar27 = uVar18;
    if ((uVar24 >> 2 & 1) == 0) {
      uVar27 = uVar18 & 0xff7fffff;
      *(uint *)(param_1 + 0x16c) = uVar27;
      *(uint *)(param_1 + 0x168) = *(uint *)(param_1 + 0x168) & 0xffffdfff;
      if (uVar25 == 0) {
        uVar27 = uVar18 & 0xff7ffe7f;
        *(uint *)(param_1 + 0x16c) = uVar27;
      }
    }
    uVar18 = *(uint *)(param_1 + 0x16c);
    if (((uVar18 & 0x1100) == 0x1100) && ((uVar24 >> 1 & 1) == 0)) {
      cVar2 = *(char *)(param_1 + 0x2b0);
      sVar23 = *(short *)(param_1 + 0x2c8);
      sVar26 = *(short *)(param_1 + 0x340);
      if (cVar2 == '\x02') {
        sVar23 = sVar23 * 0x55;
        sVar26 = sVar26 * 0x55;
      }
      else if (cVar2 == '\x04') {
        sVar23 = sVar23 * 0x11;
        sVar26 = sVar26 * 0x11;
      }
      else if (cVar2 == '\x01') {
        sVar23 = sVar23 * 0xff;
        sVar26 = sVar26 * 0xff;
      }
      *(short *)(param_1 + 0x2c6) = sVar23;
      *(short *)(param_1 + 0x2c4) = sVar23;
      *(short *)(param_1 + 0x2c2) = sVar23;
      if ((uVar27 >> 0x19 & 1) == 0) {
        *(short *)(param_1 + 0x33e) = sVar26;
        *(short *)(param_1 + 0x33c) = sVar26;
        *(short *)(param_1 + 0x33a) = sVar26;
      }
    }
  }
  if (((uVar18 & 0x380) == 0x280) && (*(char *)(param_1 + 0x2b0) != '\x10')) {
    *(short *)(param_1 + 0x2c2) =
         (short)((uint)*(ushort *)(param_1 + 0x2c2) * 0xff + 0x807f >> 0x10);
    *(short *)(param_1 + 0x2c4) =
         (short)((uint)*(ushort *)(param_1 + 0x2c4) * 0xff + 0x807f >> 0x10);
    *(short *)(param_1 + 0x2c6) =
         (short)((uint)*(ushort *)(param_1 + 0x2c6) * 0xff + 0x807f >> 0x10);
    *(short *)(param_1 + 0x2c8) =
         (short)((uint)*(ushort *)(param_1 + 0x2c8) * 0xff + 0x807f >> 0x10);
  }
  if ((((uVar27 & 0x4000400) != 0) && ((uVar18 & 0x180) == 0x80)) &&
     (*(char *)(param_1 + 0x2b0) == '\x10')) {
    uVar28 = *(undefined8 *)(param_1 + 0x2c2);
    *(undefined8 *)(param_1 + 0x2c2) =
         CONCAT26((short)((ulong)uVar28 >> 0x30) * 0x101,
                  CONCAT24((short)((ulong)uVar28 >> 0x20) * 0x101,
                           CONCAT22((short)((ulong)uVar28 >> 0x10) * 0x101,(short)uVar28 * 0x101)));
  }
  *(undefined8 *)(param_1 + 0x2ca) = *(undefined8 *)(param_1 + 0x2c0);
  *(undefined2 *)(param_1 + 0x2d2) = *(undefined2 *)(param_1 + 0x2c8);
  if ((uVar27 >> 0xd & 1) == 0) {
    if ((uVar27 & 0x600000) != 0) {
      iVar13 = png_gamma_significant(*(undefined4 *)(param_1 + 0x510));
      if ((iVar13 != 0) ||
         (iVar13 = png_gamma_significant(*(undefined4 *)(param_1 + 0x2ec)), iVar13 != 0))
      goto LAB_009628c0;
      uVar27 = *(uint *)(param_1 + 0x16c);
    }
    if ((uVar27 >> 7 & 1) == 0) {
      if ((uVar27 >> 0x17 & 1) != 0) {
LAB_00962b84:
        iVar13 = png_gamma_significant(*(undefined4 *)(param_1 + 0x2ec));
        if (iVar13 == 0) {
          uVar18 = *(uint *)(param_1 + 0x16c);
          goto LAB_00962b94;
        }
        goto LAB_009628c0;
      }
    }
    else {
      iVar13 = png_gamma_significant(*(undefined4 *)(param_1 + 0x510));
      if (((iVar13 != 0) ||
          (iVar13 = png_gamma_significant(*(undefined4 *)(param_1 + 0x2ec)), iVar13 != 0)) ||
         ((*(char *)(param_1 + 0x2ba) == '\x03' &&
          (iVar13 = png_gamma_significant(*(undefined4 *)(param_1 + 700)), iVar13 != 0))))
      goto LAB_009628c0;
      uVar18 = *(uint *)(param_1 + 0x16c);
      if ((uVar18 >> 0x17 & 1) != 0) goto LAB_00962b84;
LAB_00962b94:
      if ((uVar18 >> 7 & 1) != 0) {
        if (*(char *)(param_1 + 0x2af) != '\x03') {
          return;
        }
        uVar4 = *(ushort *)(param_1 + 0x2c2);
        uVar5 = *(ushort *)(param_1 + 0x2c4);
        uVar6 = *(ushort *)(param_1 + 0x2c6);
        uVar7 = *(ushort *)(param_1 + 0x2a8);
        pbVar20 = (byte *)(*(byte **)(param_1 + 0x298));
        if (uVar7 != 0) {
          lVar21 = 0;
          do {
            bVar9 = *(byte *)(*(long *)(param_1 + 0x330) + lVar21);
            if (bVar9 == 0) {
              *pbVar20 = (byte)uVar4;
              pbVar20[1] = (byte)uVar5;
              pbVar20[2] = (byte)uVar6;
            }
            else if (bVar9 != 0xff) {
              uVar18 = (uint)bVar9 * (uint)*pbVar20 + 0x80 + (0xff - (uint)bVar9) * (uVar4 & 0xff) &
                       0xffff;
              *pbVar20 = (byte)(uVar18 + (uVar18 >> 8) >> 8);
              uVar18 = (uint)*(byte *)(*(long *)(param_1 + 0x330) + lVar21);
              uVar18 = uVar18 * pbVar20[1] + 0x80 + (0xff - uVar18) * (uVar5 & 0xff) & 0xffff;
              pbVar20[1] = (byte)(uVar18 + (uVar18 >> 8) >> 8);
              uVar18 = (uint)*(byte *)(*(long *)(param_1 + 0x330) + lVar21);
              uVar18 = uVar18 * pbVar20[2] + 0x80 + (0xff - uVar18) * (uVar6 & 0xff) & 0xffff;
              pbVar20[2] = (byte)(uVar18 + (uVar18 >> 8) >> 8);
            }
            lVar21 = lVar21 + 1;
            pbVar20 = (byte *)(pbVar20 + 3);
          } while ((uint)uVar7 != (uint)lVar21 && (int)(uint)lVar21 <= (int)(uint)uVar7);
          uVar18 = *(uint *)(param_1 + 0x16c);
        }
        *(uint *)(param_1 + 0x16c) = uVar18 & 0xffffff7f;
      }
    }
LAB_00962774:
    uVar18 = *(uint *)(param_1 + 0x16c);
    if ((uVar18 & 0x1008) != 8) {
      return;
    }
    if (*(char *)(param_1 + 0x2af) != '\x03') {
      return;
    }
  }
  else {
LAB_009628c0:
    png_build_gamma_table(param_1,*(undefined1 *)(param_1 + 0x2b0));
    uVar18 = *(uint *)(param_1 + 0x16c);
    if ((uVar18 >> 7 & 1) != 0) {
      if ((uVar18 & 0x600000) != 0) {
        png_warning(param_1,"libpng does not support gamma+background+rgb_to_gray");
      }
      cVar2 = *(char *)(param_1 + 0x2ba);
      if (*(char *)(param_1 + 0x2af) == '\x03') {
        pbVar20 = (byte *)(*(byte **)(param_1 + 0x298));
        uVar4 = *(ushort *)(param_1 + 0x2a0);
        if (cVar2 == '\x02') {
          lVar22 = *(long *)(param_1 + 0x2f0);
          lVar21 = *(long *)(param_1 + 0x308);
          uVar24 = (uint)*(byte *)(lVar21 + (ulong)*(ushort *)(param_1 + 0x2c2));
          uVar17 = (uint)*(byte *)(lVar21 + (ulong)*(ushort *)(param_1 + 0x2c4));
          bVar9 = *(byte *)(lVar22 + (ulong)*(ushort *)(param_1 + 0x2c2));
          bVar10 = *(byte *)(lVar22 + (ulong)*(ushort *)(param_1 + 0x2c4));
          bVar11 = *(byte *)(lVar22 + (ulong)*(ushort *)(param_1 + 0x2c6));
          uVar18 = (uint)*(byte *)(lVar21 + (ulong)*(ushort *)(param_1 + 0x2c6));
        }
        else {
          if (cVar2 == '\x01') {
            uVar15 = *(undefined4 *)(param_1 + 0x2ec);
            uVar16 = 100000;
          }
          else if (cVar2 == '\x03') {
            uVar15 = (decltype(uVar15))png_reciprocal(*(undefined4 *)(param_1 + 700));
            uVar16 = (decltype(uVar16))png_reciprocal2(*(undefined4 *)(param_1 + 700),*(undefined4 *)(param_1 + 0x2ec)
                                    );
          }
          else {
            uVar16 = 100000;
            uVar15 = 100000;
          }
          iVar13 = png_gamma_significant(uVar16);
          if (iVar13 == 0) {
            bVar9 = *(byte *)(param_1 + 0x2c2);
            bVar10 = *(byte *)(param_1 + 0x2c4);
            bVar11 = *(byte *)(param_1 + 0x2c6);
          }
          else {
            bVar9 = png_gamma_8bit_correct(*(undefined2 *)(param_1 + 0x2c2),uVar16);
            bVar10 = png_gamma_8bit_correct(*(undefined2 *)(param_1 + 0x2c4),uVar16);
            bVar11 = png_gamma_8bit_correct(*(undefined2 *)(param_1 + 0x2c6),uVar16);
          }
          iVar13 = png_gamma_significant(uVar15);
          if (iVar13 == 0) {
            uVar24 = (uint)*(byte *)(param_1 + 0x2c2);
            uVar17 = (uint)*(byte *)(param_1 + 0x2c4);
            uVar18 = (uint)*(byte *)(param_1 + 0x2c6);
          }
          else {
            uVar24 = (decltype(uVar24))png_gamma_8bit_correct(*(undefined2 *)(param_1 + 0x2c2),uVar15);
            uVar24 = uVar24 & 0xff;
            uVar17 = (decltype(uVar17))png_gamma_8bit_correct(*(undefined2 *)(param_1 + 0x2c4),uVar15);
            uVar17 = uVar17 & 0xff;
            uVar18 = (decltype(uVar18))png_gamma_8bit_correct(*(undefined2 *)(param_1 + 0x2c6),uVar15);
            uVar18 = uVar18 & 0xff;
          }
        }
        if (uVar4 != 0) {
          lVar21 = 0;
          uVar25 = 0;
          do {
            if (((int)uVar25 < (int)(uint)*(ushort *)(param_1 + 0x2a8)) &&
               (bVar3 = *(byte *)(*(long *)(param_1 + 0x330) + lVar21), bVar3 != 0xff)) {
              if (bVar3 == 0) {
                *pbVar20 = bVar9;
                pbVar20[1] = bVar10;
                pbVar20[2] = bVar11;
              }
              else {
                uVar27 = (0xff - (uint)bVar3) * uVar24 +
                         (uint)bVar3 * (uint)*(byte *)(*(long *)(param_1 + 0x308) + (ulong)*pbVar20)
                         + 0x80 & 0xffff;
                *pbVar20 = *(byte *)(*(long *)(param_1 + 0x300) +
                                    ((ulong)(uVar27 + (uVar27 >> 8) >> 8) & 0xff));
                uVar27 = (uint)*(byte *)(*(long *)(param_1 + 0x330) + lVar21);
                uVar27 = (0xff - uVar27) * uVar17 +
                         uVar27 * *(byte *)(*(long *)(param_1 + 0x308) + (ulong)pbVar20[1]) + 0x80 &
                         0xffff;
                pbVar20[1] = *(byte *)(*(long *)(param_1 + 0x300) +
                                      ((ulong)(uVar27 + (uVar27 >> 8) >> 8) & 0xff));
                uVar27 = (uint)*(byte *)(*(long *)(param_1 + 0x330) + lVar21);
                uVar27 = (0xff - uVar27) * uVar18 +
                         uVar27 * *(byte *)(*(long *)(param_1 + 0x308) + (ulong)pbVar20[2]) + 0x80 &
                         0xffff;
                pbVar20[2] = *(byte *)(*(long *)(param_1 + 0x300) +
                                      ((ulong)(uVar27 + (uVar27 >> 8) >> 8) & 0xff));
              }
            }
            else {
              *pbVar20 = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)*pbVar20);
              pbVar20[1] = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)pbVar20[1]);
              pbVar20[2] = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)pbVar20[2]);
            }
            uVar25 = uVar25 + 1;
            lVar21 = lVar21 + 1;
            pbVar20 = (byte *)(pbVar20 + 3);
          } while (uVar4 != uVar25);
        }
        *(uint *)(param_1 + 0x16c) = *(uint *)(param_1 + 0x16c) & 0xffffdf7f;
      }
      else {
        if (cVar2 == '\x02') {
          uVar15 = (decltype(uVar15))png_reciprocal(*(undefined4 *)(param_1 + 0x510));
          uVar16 = (decltype(uVar16))png_reciprocal2(*(undefined4 *)(param_1 + 0x510),*(undefined4 *)(param_1 + 0x2ec)
                                  );
        }
        else if (cVar2 == '\x03') {
          uVar15 = (decltype(uVar15))png_reciprocal(*(undefined4 *)(param_1 + 700));
          uVar16 = (decltype(uVar16))png_reciprocal2(*(undefined4 *)(param_1 + 700),*(undefined4 *)(param_1 + 0x2ec));
        }
        else {
          if (cVar2 != '\x01') {
                    /* WARNING: Subroutine does not return */
            png_error(param_1,"invalid background gamma type");
          }
          uVar15 = *(undefined4 *)(param_1 + 0x2ec);
          uVar16 = 100000;
        }
        iVar13 = png_gamma_significant(uVar15);
        iVar14 = png_gamma_significant(uVar16);
        if (iVar13 != 0) {
          uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(undefined2 *)(param_1 + 0x2c8),uVar15);
          *(undefined2 *)(param_1 + 0x2d2) = uVar12;
        }
        if (iVar14 != 0) {
          uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(undefined2 *)(param_1 + 0x2c8),uVar16);
          *(undefined2 *)(param_1 + 0x2c8) = uVar12;
        }
        if (((*(short *)(param_1 + 0x2c4) == *(short *)(param_1 + 0x2c2)) &&
            (*(short *)(param_1 + 0x2c6) == *(short *)(param_1 + 0x2c4))) &&
           (sVar23 = *(short *)(param_1 + 0x2c8), sVar23 == *(short *)(param_1 + 0x2c6))) {
          uVar12 = *(undefined2 *)(param_1 + 0x2d2);
          *(undefined2 *)(param_1 + 0x2d0) = uVar12;
          *(undefined2 *)(param_1 + 0x2ce) = uVar12;
          *(undefined2 *)(param_1 + 0x2cc) = uVar12;
          *(short *)(param_1 + 0x2c6) = sVar23;
          *(short *)(param_1 + 0x2c4) = sVar23;
        }
        else {
          if (iVar13 != 0) {
            uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(short *)(param_1 + 0x2c2),uVar15);
            *(undefined2 *)(param_1 + 0x2cc) = uVar12;
            uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(undefined2 *)(param_1 + 0x2c4),uVar15);
            *(undefined2 *)(param_1 + 0x2ce) = uVar12;
            uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(undefined2 *)(param_1 + 0x2c6),uVar15);
            *(undefined2 *)(param_1 + 0x2d0) = uVar12;
          }
          if (iVar14 != 0) {
            uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(undefined2 *)(param_1 + 0x2c2),uVar16);
            *(undefined2 *)(param_1 + 0x2c2) = uVar12;
            uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(undefined2 *)(param_1 + 0x2c4),uVar16);
            *(undefined2 *)(param_1 + 0x2c4) = uVar12;
            uVar12 = (decltype(uVar12))png_gamma_correct(param_1,*(undefined2 *)(param_1 + 0x2c6),uVar16);
            *(undefined2 *)(param_1 + 0x2c6) = uVar12;
          }
        }
        *(undefined1 *)(param_1 + 0x2ba) = 1;
      }
      goto LAB_00962774;
    }
    if (*(char *)(param_1 + 0x2af) != '\x03') {
      return;
    }
    if (((uVar18 >> 0xc & 1) == 0) || ((uVar18 & 0x600000) == 0)) {
      uVar4 = *(ushort *)(param_1 + 0x2a0);
      pbVar20 = (byte *)(*(byte **)(param_1 + 0x298));
      if (uVar4 != 0) {
        pbVar19 = (byte *)(pbVar20);
        do {
          pbVar1 = (byte *)(pbVar19 + 3);
          *pbVar19 = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)*pbVar19);
          pbVar19[1] = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)pbVar19[1]);
          pbVar19[2] = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)pbVar19[2]);
          pbVar19 = (byte *)(pbVar1);
        } while (pbVar1 != pbVar20 + ((ulong)(uVar4 - 1) + 1) * 3);
        uVar18 = *(uint *)(param_1 + 0x16c);
      }
      *(uint *)(param_1 + 0x16c) = uVar18 & 0xffffdfff;
      goto LAB_00962774;
    }
    if ((uVar18 & 0x1008) != 8) {
      return;
    }
  }
  bVar9 = *(byte *)(param_1 + 800);
  *(uint *)(param_1 + 0x16c) = uVar18 & 0xfffffff7;
  uVar18 = (uint)*(ushort *)(param_1 + 0x2a0);
  if (-(uint)bVar9 + 7 < 7) {
    if (uVar18 != 0) {
      lVar21 = 0;
      do {
        *(char *)(*(long *)(param_1 + 0x298) + lVar21) =
             (char)((int)(uint)*(byte *)(*(long *)(param_1 + 0x298) + lVar21) >>
                   (-(uint)bVar9 + 8 & 0x1f));
        lVar21 = lVar21 + 3;
      } while (lVar21 != ((ulong)(uVar18 - 1) + 1) * 3);
      iVar13 = -(uint)*(byte *)(param_1 + 0x321);
      if (iVar13 + 7U < 7) goto LAB_0096298c;
      bVar9 = *(byte *)(param_1 + 0x322);
      goto joined_r0x009629cc;
    }
  }
  else {
    iVar13 = -(uint)*(byte *)(param_1 + 0x321);
    if (iVar13 + 7U < 7) {
      if (uVar18 == 0) {
        return;
      }
LAB_0096298c:
      lVar21 = 0;
      iVar14 = 0;
      do {
        iVar14 = iVar14 + 1;
        lVar22 = *(long *)(param_1 + 0x298) + lVar21;
        lVar21 = lVar21 + 3;
        *(char *)(lVar22 + 1) = (char)((int)(uint)*(byte *)(lVar22 + 1) >> (iVar13 + 8U & 0x1f));
      } while (iVar14 < (int)uVar18);
      bVar9 = *(byte *)(param_1 + 0x322);
joined_r0x009629cc:
      iVar13 = -(uint)bVar9;
      if (6 < iVar13 + 7U) {
        return;
      }
      goto LAB_009629d0;
    }
  }
  iVar13 = -(uint)*(byte *)(param_1 + 0x322);
  if (6 < iVar13 + 7U) {
    return;
  }
  if (uVar18 == 0) {
    return;
  }
LAB_009629d0:
  lVar21 = 0;
  iVar14 = 0;
  do {
    iVar14 = iVar14 + 1;
    lVar22 = *(long *)(param_1 + 0x298) + lVar21;
    lVar21 = lVar21 + 3;
    *(char *)(lVar22 + 2) = (char)((int)(uint)*(byte *)(lVar22 + 2) >> (iVar13 + 8U & 0x1f));
  } while (iVar14 < (int)uVar18);
  return;
}

static lift_fn_register lift_reg_lift_c_png_init_read_transformations_862608(0x862608UL, (void *)static_cast<void (*)(long)>(&lift_c_png_init_read_transformations));
