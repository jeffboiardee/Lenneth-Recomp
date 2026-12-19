#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void FUN_0096026c(uint *, long) LIFT_C_LABEL("FUN_0096026c");
void FUN_00960480(uint, undefined1, char *, byte *, long) LIFT_C_LABEL("FUN_00960480");
// png_do_read_transformations @ 0x963518

/* WARNING: Type propagation algorithm not settling */

void lift_c_png_do_read_transformations(long param_1,uint *param_2) LIFT_C_LABEL("png_do_read_transformations");
void lift_c_png_do_read_transformations(long param_1,uint *param_2)

{
  undefined8 *puVar1;
  uint uVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  ushort uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  byte bVar9;
  lift_vreg auVar10;
  lift_vreg auVar11;
  lift_vreg auVar12;
  undefined8 uVar13;
  bool bVar14;
  undefined8 *puVar26;
  undefined8 *puVar25;
  undefined8 *puVar24;
  undefined1 *puVar23;
  undefined1 *puVar22;
  undefined1 *puVar21;
  undefined1 *puVar20;
  undefined1 *puVar19;
  undefined1 *puVar18;
  undefined1 *puVar17;
  undefined1 *puVar16;
  undefined1 *puVar15;
  byte *pbVar55;
  byte *pbVar54;
  byte *pbVar53;
  byte *pbVar52;
  byte *pbVar51;
  byte *pbVar50;
  byte *pbVar49;
  byte *pbVar48;
  byte *pbVar47;
  byte *pbVar46;
  byte *pbVar45;
  byte *pbVar44;
  byte *pbVar43;
  byte *pbVar42;
  byte *pbVar41;
  byte *pbVar40;
  byte *pbVar39;
  byte *pbVar38;
  byte *pbVar37;
  byte *pbVar36;
  byte *pbVar35;
  byte *pbVar34;
  byte *pbVar33;
  byte *pbVar32;
  byte *pbVar31;
  byte *pbVar30;
  byte *pbVar29;
  byte *pbVar28;
  byte *pbVar27;
  short sVar56;
  uint uVar57;
  uint uVar58;
  undefined8 *puVar60;
  undefined8 *puVar59;
  undefined1 *puVar61;
  byte *pbVar62;
  undefined1 *puVar63;
  char *pcVar64;
  char *pcVar65;
  ulong uVar66;
  undefined8 *puVar67;
  byte *pbVar68;
  uint uVar69;
  long lVar70;
  byte *pbVar71;
  ulong *puVar72;
  char *pcVar73;
  char cVar74;
  uint uVar75;
  long lVar76;
  ulong uVar77;
  undefined1 *puVar78;
  char *pcVar79;
  long lVar80;
  uint uVar81;
  ushort uVar82;
  ulong uVar83;
  ulong *puVar84;
  uint uVar85;
  long lVar86;
  int iVar87;
  int iVar88;
  byte *pbVar89;
  undefined1 uVar90;
  lift_vreg auVar91;
  lift_vreg auVar92;
  lift_vreg auVar93;
  undefined1 uVar94;
  undefined1 uVar95;
  undefined1 uVar96;
  lift_vreg auVar97;
  lift_vreg auVar98;
  byte bVar99;
  byte bVar102;
  byte bVar103;
  lift_vreg auVar100;
  lift_vreg auVar101;
  lift_vreg auVar104;
  lift_vreg auVar105;
  uint local_10 [4];
  
  lVar70 = *(long *)(param_1 + 0x260);
  if (lVar70 == 0) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"NULL row buffer");
  }
  if ((*(uint *)(param_1 + 0x168) & 0x4040) == 0x4000) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"Uninitialized row");
  }
  uVar57 = *(uint *)(param_1 + 0x16c);
  if ((uVar57 >> 0xc & 1) == 0) {
LAB_009635ac:
    if (((*(uint *)(param_1 + 0x16c) & 0x40080) == 0x40000) && ((param_2[4] & 0xfd) == 4)) {
      png_do_strip_channel(param_2,*(long *)(param_1 + 0x260) + 1,0);
    }
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 & 0x600000) != 0) {
      bVar99 = (byte)param_2[4];
      pbVar89 = (byte *)(*(byte **)(param_1 + 0x260));
      if ((bVar99 & 3) == 2) {
        cVar74 = *(char *)((long)param_2 + 0x11);
        uVar82 = *(ushort *)(param_1 + 0x44a);
        pbVar62 = (byte *)(pbVar89 + 1);
        uVar6 = *(ushort *)(param_1 + 0x44c);
        uVar57 = *param_2;
        bVar102 = bVar99 >> 2;
        iVar87 = 0x8000 - ((uint)uVar6 + (uint)uVar82);
        uVar85 = (uint)uVar82;
        uVar75 = (uint)uVar6;
        if (cVar74 == '\b') {
          if ((*(long *)(param_1 + 0x300) == 0) || (*(long *)(param_1 + 0x308) == 0)) {
            if (uVar57 == 0) goto LAB_00965cb0;
            if ((bVar102 & 1) == 0) {
              bVar14 = false;
              pbVar71 = (byte *)(pbVar62);
              do {
                bVar99 = *pbVar62;
                pbVar55 = (byte *)(pbVar62 + 3);
                uVar69 = (uint)(ulong)bVar99;
                uVar58 = (uint)(ulong)pbVar62[2];
                uVar81 = (uint)(ulong)pbVar62[1];
                if (uVar69 != uVar58 || bVar99 != uVar81) {
                  bVar14 = true;
                }
                bVar102 = (byte)(uVar69 * uVar85 + uVar81 * uVar75 + uVar58 * iVar87 >> 0xf);
                if (uVar69 == uVar58 && bVar99 == uVar81) {
                  bVar102 = bVar99;
                }
                *pbVar71 = bVar102;
                pbVar62 = (byte *)(pbVar55);
                pbVar71 = (byte *)(pbVar71 + 1);
              } while (pbVar55 != pbVar89 + (ulong)(uVar57 - 1) * 3 + 4);
            }
            else {
              bVar14 = false;
              pbVar71 = (byte *)(pbVar62);
              do {
                bVar99 = *pbVar71;
                if ((uint)(ulong)bVar99 != (uint)pbVar71[2] || (uint)(ulong)bVar99 != (uint)pbVar71[1]) {
                  bVar14 = true;
                  bVar99 = (byte)(bVar99 * uVar85 + pbVar71[1] * uVar75 + (uint)pbVar71[2] * iVar87
                                 >> 0xf);
                }
                pbVar55 = (byte *)(pbVar62 + 2);
                *pbVar62 = bVar99;
                pbVar62[1] = pbVar71[3];
                pbVar62 = (byte *)(pbVar55);
                pbVar71 = (byte *)(pbVar71 + 4);
              } while (pbVar55 != pbVar89 + (ulong)(uVar57 - 1) * 2 + 3);
            }
          }
          else {
            if (uVar57 == 0) goto LAB_00965cb0;
            if ((bVar102 & 1) == 0) {
              pbVar71 = (byte *)(pbVar89 + 2);
              bVar14 = false;
              do {
                bVar99 = *pbVar62;
                if ((bVar99 == pbVar62[2]) && (bVar99 == pbVar62[1])) {
                  if (*(long *)(param_1 + 0x2f0) != 0) {
                    bVar99 = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)bVar99);
                  }
                }
                else {
                  lVar70 = *(long *)(param_1 + 0x308);
                  bVar14 = true;
                  bVar99 = *(byte *)(*(long *)(param_1 + 0x300) +
                                    (ulong)(*(byte *)(lVar70 + (ulong)pbVar62[1]) * uVar75 +
                                            *(byte *)(lVar70 + (ulong)bVar99) * uVar85 + 0x4000 +
                                            (uint)*(byte *)(lVar70 + (ulong)pbVar62[2]) * iVar87 >>
                                           0xf));
                }
                pbVar62 = (byte *)(pbVar62 + 3);
                pbVar71[-1] = bVar99;
                pbVar71 = (byte *)(pbVar71 + 1);
              } while (pbVar62 != pbVar89 + (ulong)(uVar57 - 1) * 3 + 4);
            }
            else {
              bVar14 = false;
              pbVar71 = (byte *)(pbVar89);
              do {
                bVar99 = *pbVar62;
                if ((bVar99 == pbVar62[2]) && (bVar99 == pbVar62[1])) {
                  if (*(long *)(param_1 + 0x2f0) != 0) {
                    bVar99 = *(byte *)(*(long *)(param_1 + 0x2f0) + (ulong)bVar99);
                  }
                  pbVar71[1] = bVar99;
                }
                else {
                  lVar70 = *(long *)(param_1 + 0x308);
                  bVar14 = true;
                  pbVar71[1] = *(byte *)(*(long *)(param_1 + 0x300) +
                                        (ulong)((uint)*(byte *)(lVar70 + (ulong)pbVar62[1]) *
                                                (uint)uVar6 +
                                                (uint)*(byte *)(lVar70 + (ulong)bVar99) *
                                                (uint)uVar82 + 0x4000 +
                                                (uint)*(byte *)(lVar70 + (ulong)pbVar62[2]) * iVar87
                                               >> 0xf));
                }
                pbVar55 = (byte *)(pbVar62 + 4);
                pbVar71[2] = pbVar62[3];
                pbVar62 = (byte *)(pbVar55);
                pbVar71 = (byte *)(pbVar71 + 2);
              } while (pbVar55 != pbVar89 + (ulong)(uVar57 - 1) * 4 + 5);
            }
          }
LAB_00964518:
          bVar99 = (byte)param_2[4];
          cVar74 = *(char *)((long)param_2 + 0x11);
        }
        else {
          if ((*(long *)(param_1 + 0x318) == 0) || (*(long *)(param_1 + 0x310) == 0)) {
            if (uVar57 == 0) goto LAB_00965cb0;
            if ((bVar102 & 1) == 0) {
              bVar14 = false;
              pbVar71 = (byte *)(pbVar62);
              do {
                bVar99 = pbVar71[2];
                pbVar55 = (byte *)(pbVar62 + 2);
                bVar102 = pbVar71[3];
                bVar103 = pbVar71[4];
                uVar69 = (uint)CONCAT11(*pbVar71,pbVar71[1]);
                bVar9 = pbVar71[5];
                uVar58 = (decltype(uVar58))CONCAT11(bVar99,bVar102) * uVar75 + uVar69 * uVar85 + 0x4000 +
                         (uint)CONCAT11(bVar103,bVar9) * iVar87;
                pbVar62[1] = (byte)(uVar58 >> 0xf);
                if (uVar69 != CONCAT11(bVar103,bVar9) || uVar69 != CONCAT11(bVar99,bVar102)) {
                  bVar14 = true;
                }
                *pbVar62 = (byte)(uVar58 >> 0x17);
                pbVar62 = (byte *)(pbVar55);
                pbVar71 = (byte *)(pbVar71 + 6);
              } while (pbVar55 != pbVar89 + (ulong)(uVar57 - 1) * 2 + 3);
            }
            else {
              bVar14 = false;
              pbVar71 = (byte *)(pbVar62);
              do {
                bVar99 = pbVar71[2];
                pbVar55 = (byte *)(pbVar62 + 4);
                bVar102 = pbVar71[3];
                bVar103 = pbVar71[4];
                uVar69 = (uint)CONCAT11(*pbVar71,pbVar71[1]);
                bVar9 = pbVar71[5];
                uVar58 = (decltype(uVar58))CONCAT11(bVar99,bVar102) * uVar75 + uVar69 * uVar85 + 0x4000 +
                         (uint)CONCAT11(bVar103,bVar9) * iVar87;
                pbVar62[1] = (byte)(uVar58 >> 0xf);
                *pbVar62 = (byte)(uVar58 >> 0x17);
                pbVar62[2] = pbVar71[6];
                if (uVar69 != CONCAT11(bVar103,bVar9) || uVar69 != CONCAT11(bVar99,bVar102)) {
                  bVar14 = true;
                }
                pbVar62[3] = pbVar71[7];
                pbVar62 = (byte *)(pbVar55);
                pbVar71 = (byte *)(pbVar71 + 8);
              } while (pbVar55 != pbVar89 + (ulong)(uVar57 - 1) * 4 + 5);
            }
            goto LAB_00964518;
          }
          if (uVar57 != 0) {
            bVar14 = false;
            uVar58 = 0;
            pbVar89 = (byte *)(pbVar62);
            do {
              bVar99 = *pbVar89;
              bVar103 = pbVar89[1];
              sVar56 = CONCAT11(bVar99,bVar103);
              if ((sVar56 == CONCAT11(pbVar89[4],pbVar89[5])) &&
                 (sVar56 == CONCAT11(pbVar89[2],pbVar89[3]))) {
                if (*(long *)(param_1 + 0x2f8) != 0) {
                  sVar56 = *(short *)(*(long *)(*(long *)(param_1 + 0x2f8) +
                                               (long)((int)(uint)bVar103 >>
                                                     (*(uint *)(param_1 + 0x2e8) & 0x1f)) * 8) +
                                     (ulong)bVar99 * 2);
                }
              }
              else {
                uVar69 = *(uint *)(param_1 + 0x2e8);
                lVar70 = *(long *)(param_1 + 0x318);
                bVar14 = true;
                uVar81 = *(ushort *)
                          (*(long *)(lVar70 + (long)((int)(uint)(ulong)pbVar89[3] >> (uVar69 & 0x1f)) * 8)
                          + (ulong)pbVar89[2] * 2) * uVar75 +
                         *(ushort *)
                          (*(long *)(lVar70 + (long)((int)(uint)bVar103 >> (uVar69 & 0x1f)) * 8) +
                          (ulong)bVar99 * 2) * uVar85 + 0x4000 +
                         (uint)*(ushort *)
                                (*(long *)(lVar70 + (long)((int)(uint)(ulong)pbVar89[5] >> (uVar69 & 0x1f))
                                                    * 8) + (ulong)pbVar89[4] * 2) * iVar87;
                sVar56 = *(short *)(*(long *)(*(long *)(param_1 + 0x310) +
                                             (long)((int)(uVar81 >> 0xf & 0xff) >> (uVar69 & 0x1f))
                                             * 8) + ((ulong)(uVar81 >> 0x17) & 0xff) * 2);
              }
              pbVar62[1] = (byte)sVar56;
              *pbVar62 = (byte)((ushort)sVar56 >> 8);
              if ((bVar102 & 1) == 0) {
                pbVar55 = (byte *)(pbVar89 + 6);
                pbVar71 = (byte *)(pbVar62 + 2);
              }
              else {
                pbVar71 = (byte *)(pbVar62 + 4);
                pbVar55 = (byte *)(pbVar89 + 8);
                pbVar62[2] = pbVar89[6];
                pbVar62[3] = pbVar89[7];
              }
              uVar58 = uVar58 + 1;
              pbVar62 = (byte *)(pbVar71);
              pbVar89 = (byte *)(pbVar55);
            } while (uVar58 != uVar57);
            goto LAB_00964518;
          }
LAB_00965cb0:
          bVar14 = false;
        }
        cVar3 = *(char *)((long)param_2 + 0x12);
        *(byte *)(param_2 + 4) = bVar99 & 0xfd;
        *(char *)((long)param_2 + 0x12) = cVar3 + -2;
        bVar99 = cVar74 * (cVar3 + -2);
        *(byte *)((long)param_2 + 0x13) = bVar99;
        if (bVar99 < 8) {
          uVar83 = (ulong)uVar57 * (ulong)bVar99 + 7 >> 3;
        }
        else {
          uVar83 = (ulong)uVar57 * (ulong)(bVar99 >> 3);
        }
        *(ulong *)(param_2 + 2) = uVar83;
        uVar57 = *(uint *)(param_1 + 0x16c);
        if (bVar14) {
          *(undefined1 *)(param_1 + 0x448) = 1;
          uVar85 = uVar57 & 0x600000;
          if (uVar85 == 0x400000) {
            png_warning(param_1,"png_do_rgb_to_gray found nongray pixel");
            uVar57 = *(uint *)(param_1 + 0x16c);
            uVar85 = uVar57 & 0x600000;
          }
          if (uVar85 == 0x200000) {
                    /* WARNING: Subroutine does not return */
            png_error(param_1,"png_do_rgb_to_gray found nongray pixel");
          }
        }
      }
    }
  }
  else {
    cVar74 = (char)param_2[4];
    if (cVar74 == '\x03') {
      bVar99 = *(byte *)((long)param_2 + 0x11);
      lVar70 = lVar70 + 1;
      lVar76 = *(long *)(param_1 + 0x298);
      lVar80 = *(long *)(param_1 + 0x330);
      uVar82 = *(ushort *)(param_1 + 0x2a8);
      uVar57 = *param_2;
      uVar83 = (ulong)uVar57;
      if (bVar99 < 8) {
        if (bVar99 == 2) {
          pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
          if (uVar57 != 0) {
            pbVar62 = (byte *)(pbVar89);
            pbVar71 = (byte *)(lVar70 + (ulong)(uVar57 - 1 >> 2));
            uVar85 = (~(uVar57 + 3) & 3) << 1;
            do {
              uVar75 = uVar85 + 2;
              if (uVar85 == 6) {
                uVar75 = 0;
              }
              pbVar55 = (byte *)(pbVar71 + -1);
              if (uVar85 != 6) {
                pbVar55 = (byte *)(pbVar71);
              }
              pbVar68 = (byte *)(pbVar62 + -1);
              *pbVar62 = (byte)((int)(uint)*pbVar71 >> (uVar85 & 0x1f)) & 3;
              pbVar62 = (byte *)(pbVar68);
              pbVar71 = (byte *)(pbVar55);
              uVar85 = uVar75;
            } while (pbVar68 != pbVar89 + ~(ulong)(uVar57 - 1));
          }
        }
        else if (bVar99 == 4) {
          pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
          if (uVar57 != 0) {
            pbVar62 = (byte *)(pbVar89);
            pbVar71 = (byte *)(lVar70 + (ulong)(uVar57 - 1 >> 1));
            uVar85 = (uVar57 & 1) << 2;
            do {
              uVar75 = uVar85 + 4;
              if (uVar85 == 4) {
                uVar75 = 0;
              }
              pbVar55 = (byte *)(pbVar71 + -1);
              if (uVar85 != 4) {
                pbVar55 = (byte *)(pbVar71);
              }
              pbVar68 = (byte *)(pbVar62 + -1);
              *pbVar62 = (byte)((int)(uint)*pbVar71 >> (uVar85 & 0x1f)) & 0xf;
              pbVar62 = (byte *)(pbVar68);
              pbVar71 = (byte *)(pbVar55);
              uVar85 = uVar75;
            } while (pbVar68 != pbVar89 + ~(ulong)(uVar57 - 1));
          }
        }
        else if (bVar99 == 1) {
          pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
          if (uVar57 != 0) {
            pbVar62 = (byte *)(pbVar89);
            pbVar71 = (byte *)(lVar70 + (ulong)(uVar57 - 1 >> 3));
            uVar85 = ~(uVar57 + 7) & 7;
            do {
              uVar75 = 0;
              if (uVar85 != 7) {
                uVar75 = uVar85 + 1;
              }
              pbVar55 = (byte *)(pbVar71 + -1);
              if (uVar85 != 7) {
                pbVar55 = (byte *)(pbVar71);
              }
              pbVar68 = (byte *)(pbVar62 + -1);
              *pbVar62 = (byte)((int)(uint)*pbVar71 >> (uVar85 & 0x1f)) & 1;
              pbVar62 = (byte *)(pbVar68);
              pbVar71 = (byte *)(pbVar55);
              uVar85 = uVar75;
            } while (pbVar68 != pbVar89 + ~(ulong)(uVar57 - 1));
          }
        }
        *(ulong *)(param_2 + 2) = uVar83;
        *(undefined1 *)((long)param_2 + 0x11) = 8;
        *(undefined1 *)((long)param_2 + 0x13) = 8;
      }
      else if (bVar99 != 8) goto LAB_009635ac;
      if (uVar82 == 0) {
        pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
        if (uVar57 != 0) {
          pbVar62 = (byte *)(pbVar89);
          puVar78 = (undefined1 *)(lVar70 + ((ulong)(uVar57 * 3) - 1));
          do {
            *puVar78 = *(undefined1 *)(lVar76 + (ulong)*pbVar62 * 3 + 2);
            puVar78[-1] = *(undefined1 *)(lVar76 + (ulong)*pbVar62 * 3 + 1);
            pbVar71 = (byte *)(pbVar62 + -1);
            puVar78[-2] = *(undefined1 *)(lVar76 + (ulong)*pbVar62 * 3);
            pbVar62 = (byte *)(pbVar71);
            puVar78 = (undefined1 *)(puVar78 + -3);
          } while (pbVar71 != pbVar89 + ~(ulong)(uVar57 - 1));
        }
        *(undefined1 *)((long)param_2 + 0x11) = 8;
        *(undefined1 *)((long)param_2 + 0x13) = 0x18;
        *(ulong *)(param_2 + 2) = (ulong)(uVar57 * 3);
        *(undefined1 *)(param_2 + 4) = 2;
        *(undefined1 *)((long)param_2 + 0x12) = 3;
      }
      else {
        lVar86 = lVar70 + ((ulong)(uVar57 << 2) - 1);
        if (uVar57 != 0) {
          puVar78 = (undefined1 *)(lVar86 + -1);
          pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
          do {
            if (*pbVar89 < uVar82) {
              uVar90 = *(undefined1 *)(lVar80 + (ulong)*pbVar89);
            }
            else {
              uVar90 = 0xff;
            }
            puVar78[1] = uVar90;
            puVar63 = (undefined1 *)(puVar78 + -4);
            *puVar78 = *(undefined1 *)(lVar76 + (ulong)*pbVar89 * 3 + 2);
            puVar78[-1] = *(undefined1 *)(lVar76 + (ulong)*pbVar89 * 3 + 1);
            puVar78[-2] = *(undefined1 *)(lVar76 + (ulong)*pbVar89 * 3);
            puVar78 = (undefined1 *)(puVar63);
            pbVar89 = (byte *)(pbVar89 + -1);
          } while (puVar63 != (undefined1 *)(lVar86 + (ulong)(uVar57 - 1) * -4 + -5));
        }
        *(undefined1 *)((long)param_2 + 0x11) = 8;
        *(undefined1 *)((long)param_2 + 0x13) = 0x20;
        *(ulong *)(param_2 + 2) = (ulong)(uVar57 << 2);
        *(undefined1 *)(param_2 + 4) = 6;
        *(undefined1 *)((long)param_2 + 0x12) = 4;
      }
      goto LAB_009635ac;
    }
    if ((*(short *)(param_1 + 0x2a8) != 0) && ((uVar57 >> 0x19 & 1) != 0)) {
      lVar70 = lVar70 + 1;
      uVar57 = *param_2;
      uVar83 = (ulong)uVar57;
      if (cVar74 != '\0') {
        if (cVar74 != '\x02') goto LAB_009635ac;
        cVar74 = *(char *)((long)param_2 + 0x11);
        if (cVar74 == '\b') {
          cVar3 = *(char *)(param_1 + 0x33a);
          cVar4 = *(char *)(param_1 + 0x33c);
          cVar5 = *(char *)(param_1 + 0x33e);
          lVar76 = lVar70 + (uVar83 & 0x3fffffff) * 4 + -1;
          if (uVar57 != 0) {
            pcVar65 = (char *)(lVar70 + *(long *)(param_2 + 2) + -1);
            pcVar64 = (char *)(lVar76 + -1);
            do {
              if (((pcVar65[-2] == cVar3) && (pcVar65[-1] == cVar4)) && (*pcVar65 == cVar5)) {
                cVar74 = '\0';
              }
              else {
                cVar74 = -1;
              }
              pcVar64[1] = cVar74;
              pcVar73 = (char *)(pcVar64 + -4);
              *pcVar64 = *pcVar65;
              pcVar64[-1] = pcVar65[-1];
              pcVar64[-2] = pcVar65[-2];
              pcVar65 = (char *)(pcVar65 + -3);
              pcVar64 = (char *)(pcVar73);
            } while (pcVar73 != (char *)(lVar76 + (ulong)(uVar57 - 1) * -4 + -5));
            cVar74 = *(char *)((long)param_2 + 0x11);
            goto LAB_009647e0;
          }
LAB_009665b4:
          *(undefined1 *)(param_2 + 4) = 6;
          *(char *)((long)param_2 + 0x13) = cVar74 << 2;
          *(undefined1 *)((long)param_2 + 0x12) = 4;
          uVar77 = (ulong)(byte)(cVar74 << 2);
        }
        else {
          if (cVar74 == '\x10') {
            uVar82 = *(ushort *)(param_1 + 0x33a);
            uVar8 = *(undefined2 *)(param_1 + 0x33c);
            uVar7 = *(undefined2 *)(param_1 + 0x33e);
            lVar76 = lVar70 + (uVar83 & 0x1fffffff) * 8 + -1;
            if (uVar57 == 0) goto LAB_009665b4;
            pcVar65 = (char *)(lVar70 + *(long *)(param_2 + 2) + -1);
            pcVar64 = (char *)(lVar76 + -2);
            do {
              if (((((ushort)(byte)pcVar65[-5] == uVar82 >> 8) && (pcVar65[-4] == (char)uVar82)) &&
                  ((pcVar65[-3] == (char)((ushort)uVar8 >> 8) &&
                   ((pcVar65[-2] == (char)uVar8 && (pcVar65[-1] == (char)((ushort)uVar7 >> 8)))))))
                 && (*pcVar65 == (char)uVar7)) {
                cVar74 = '\0';
              }
              else {
                cVar74 = -1;
              }
              pcVar64[1] = cVar74;
              pcVar64[2] = cVar74;
              pcVar73 = (char *)(pcVar64 + -8);
              *pcVar64 = *pcVar65;
              pcVar64[-1] = pcVar65[-1];
              pcVar64[-2] = pcVar65[-2];
              pcVar64[-3] = pcVar65[-3];
              pcVar64[-4] = pcVar65[-4];
              pcVar64[-5] = pcVar65[-5];
              pcVar65 = (char *)(pcVar65 + -6);
              pcVar64 = (char *)(pcVar73);
            } while (pcVar73 != (char *)(lVar76 + (ulong)(uVar57 - 1) * -8 + -10));
            cVar74 = *(char *)((long)param_2 + 0x11);
          }
LAB_009647e0:
          bVar99 = cVar74 << 2;
          *(undefined1 *)(param_2 + 4) = 6;
          uVar77 = (ulong)bVar99;
          *(undefined1 *)((long)param_2 + 0x12) = 4;
          *(byte *)((long)param_2 + 0x13) = bVar99;
          if (bVar99 < 8) {
            *(ulong *)(param_2 + 2) = uVar83 * uVar77 + 7 >> 3;
            goto LAB_009635ac;
          }
        }
        *(ulong *)(param_2 + 2) = uVar83 * (uVar77 >> 3);
        goto LAB_009635ac;
      }
      bVar99 = *(byte *)((long)param_2 + 0x11);
      uVar77 = (ulong)bVar99;
      uVar82 = *(ushort *)(param_1 + 0x340);
      if (bVar99 < 8) {
        if (bVar99 == 2) {
          uVar82 = (uVar82 & 3) * 0x55;
          pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
          if (uVar57 != 0) {
            pbVar62 = (byte *)(lVar70 + (ulong)(uVar57 - 1 >> 2));
            pbVar71 = (byte *)(pbVar89);
            uVar85 = (~(uVar57 + 3) & 3) << 1;
            do {
              uVar75 = uVar85 + 2;
              if (uVar85 == 6) {
                uVar75 = 0;
              }
              uVar58 = (int)(uint)*pbVar62 >> (uVar85 & 0x1f) & 3;
              pbVar55 = (byte *)(pbVar62 + -1);
              if (uVar85 != 6) {
                pbVar55 = (byte *)(pbVar62);
              }
              pbVar68 = (byte *)(pbVar71 + -1);
              *pbVar71 = (byte)(uVar58 << 4) | (byte)(uVar58 << 2) | (byte)uVar58 |
                         (byte)(uVar58 << 6);
              pbVar62 = (byte *)(pbVar55);
              pbVar71 = (byte *)(pbVar68);
              uVar85 = uVar75;
            } while (pbVar68 != pbVar89 + ~(ulong)(uVar57 - 1));
          }
        }
        else if (bVar99 == 4) {
          uVar82 = (uVar82 & 0xf) * 0x11;
          pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
          iVar87 = 4;
          if ((uVar57 + 1 & 1) != 0) {
            iVar87 = 0;
          }
          if (uVar57 != 0) {
            pbVar62 = (byte *)(lVar70 + (ulong)(uVar57 - 1 >> 1));
            pbVar71 = (byte *)(pbVar89);
            do {
              iVar88 = 0;
              if (iVar87 != 4) {
                iVar88 = 4;
              }
              pbVar55 = (byte *)(pbVar62 + -1);
              if (iVar87 != 4) {
                pbVar55 = (byte *)(pbVar62);
              }
              uVar85 = (int)(uint)*pbVar62 >> iVar87 & 0xf;
              pbVar68 = (byte *)(pbVar71 + -1);
              *pbVar71 = (byte)uVar85 | (byte)(uVar85 << 4);
              pbVar62 = (byte *)(pbVar55);
              pbVar71 = (byte *)(pbVar68);
              iVar87 = iVar88;
            } while (pbVar68 != pbVar89 + ~(ulong)(uVar57 - 1));
          }
        }
        else if (bVar99 == 1) {
          uVar82 = -(uVar82 & 1);
          pcVar65 = (char *)(lVar70 + (uVar83 - 1));
          if (uVar57 != 0) {
            pbVar89 = (byte *)(lVar70 + (ulong)(uVar57 - 1 >> 3));
            pcVar64 = (char *)(pcVar65);
            uVar85 = ~(uVar57 + 7) & 7;
            do {
              uVar75 = 0;
              if (uVar85 != 7) {
                uVar75 = uVar85 + 1;
              }
              pbVar62 = (byte *)(pbVar89 + -1);
              if (uVar85 != 7) {
                pbVar62 = (byte *)(pbVar89);
              }
              pcVar73 = (char *)(pcVar64 + -1);
              *pcVar64 = -((byte)((int)(uint)*pbVar89 >> (uVar85 & 0x1f)) & 1);
              pbVar89 = (byte *)(pbVar62);
              pcVar64 = (char *)(pcVar73);
              uVar85 = uVar75;
            } while (pcVar73 != pcVar65 + ~(ulong)(uVar57 - 1));
          }
        }
        *(ulong *)(param_2 + 2) = uVar83;
        *(undefined1 *)((long)param_2 + 0x11) = 8;
        *(undefined1 *)((long)param_2 + 0x13) = 8;
LAB_009657d8:
        pcVar65 = (char *)(lVar70 + (uVar83 & 0x7fffffff) * 2 + -1);
        if (uVar57 != 0) {
          pcVar64 = (char *)(pcVar65);
          pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
          do {
            pcVar73 = (char *)(pcVar64 + -2);
            *pcVar64 = -((uVar82 & 0xff) != (ushort)*pbVar89);
            pcVar64[-1] = *pbVar89;
            pcVar64 = (char *)(pcVar73);
            pbVar89 = (byte *)(pbVar89 + -1);
          } while (pcVar73 != pcVar65 + (ulong)(uVar57 - 1) * -2 + -2);
          uVar77 = (ulong)*(byte *)((long)param_2 + 0x11);
          goto LAB_009645bc;
        }
        cVar74 = '\b';
LAB_00966594:
        bVar99 = cVar74 << 1;
        *(undefined1 *)(param_2 + 4) = 4;
        *(byte *)((long)param_2 + 0x13) = bVar99;
        *(undefined1 *)((long)param_2 + 0x12) = 2;
      }
      else {
        if (bVar99 == 8) goto LAB_009657d8;
        if (bVar99 == 0x10) {
          pcVar65 = (char *)(lVar70 + *(long *)(param_2 + 2) + -1);
          cVar74 = '\x10';
          if (uVar57 != 0) {
            pcVar64 = (char *)(lVar70 + *(long *)(param_2 + 2) * 2 + -3);
            pcVar73 = (char *)(pcVar65);
            do {
              if ((uVar82 >> 8 != (ushort)(byte)pcVar73[-1]) ||
                 (cVar74 = '\0', (char)uVar82 != *pcVar73)) {
                cVar74 = -1;
              }
              pcVar64[1] = cVar74;
              pcVar64[2] = cVar74;
              pcVar79 = (char *)(pcVar73 + -2);
              *pcVar64 = *pcVar73;
              pcVar64[-1] = pcVar73[-1];
              pcVar64 = (char *)(pcVar64 + -4);
              pcVar73 = (char *)(pcVar79);
            } while (pcVar79 != pcVar65 + (ulong)(uVar57 - 1) * -2 + -2);
            uVar77 = (ulong)*(byte *)((long)param_2 + 0x11);
            goto LAB_009645bc;
          }
          goto LAB_00966594;
        }
LAB_009645bc:
        lVar70 = (uVar77 & 0x7f) * 2;
        *(undefined1 *)(param_2 + 4) = 4;
        bVar99 = (byte)lVar70;
        *(undefined1 *)((long)param_2 + 0x12) = 2;
        *(byte *)((long)param_2 + 0x13) = bVar99;
        if (bVar99 < 8) {
          *(ulong *)(param_2 + 2) = lVar70 * uVar83 + 7 >> 3;
          goto LAB_009635ac;
        }
      }
      *(ulong *)(param_2 + 2) = (bVar99 >> 3) * uVar83;
      goto LAB_009635ac;
    }
    uVar85 = *param_2;
    uVar83 = (ulong)uVar85;
    if (cVar74 != '\0') goto LAB_009635ac;
    bVar99 = *(byte *)((long)param_2 + 0x11);
    if (bVar99 < 8) {
      lVar70 = lVar70 + 1;
      if (bVar99 == 2) {
        pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
        if (uVar85 != 0) {
          pbVar62 = (byte *)(pbVar89);
          pbVar71 = (byte *)(lVar70 + (ulong)(uVar85 - 1 >> 2));
          uVar57 = (~(uVar85 + 3) & 3) << 1;
          do {
            uVar75 = uVar57 + 2;
            if (uVar57 == 6) {
              uVar75 = 0;
            }
            uVar58 = (int)(uint)*pbVar71 >> (uVar57 & 0x1f) & 3;
            pbVar55 = (byte *)(pbVar71 + -1);
            if (uVar57 != 6) {
              pbVar55 = (byte *)(pbVar71);
            }
            pbVar68 = (byte *)(pbVar62 + -1);
            *pbVar62 = (byte)(uVar58 << 4) | (byte)(uVar58 << 2) | (byte)uVar58 |
                       (byte)(uVar58 << 6);
            pbVar62 = (byte *)(pbVar68);
            pbVar71 = (byte *)(pbVar55);
            uVar57 = uVar75;
          } while (pbVar68 != pbVar89 + ~(ulong)(uVar85 - 1));
        }
      }
      else if (bVar99 == 4) {
        pbVar89 = (byte *)(lVar70 + (uVar83 - 1));
        iVar87 = 4;
        if ((uVar85 + 1 & 1) != 0) {
          iVar87 = 0;
        }
        if (uVar85 != 0) {
          pbVar62 = (byte *)(pbVar89);
          pbVar71 = (byte *)(lVar70 + (ulong)(uVar85 - 1 >> 1));
          do {
            iVar88 = 0;
            if (iVar87 != 4) {
              iVar88 = 4;
            }
            pbVar55 = (byte *)(pbVar71 + -1);
            if (iVar87 != 4) {
              pbVar55 = (byte *)(pbVar71);
            }
            uVar57 = (int)(uint)*pbVar71 >> iVar87 & 0xf;
            pbVar68 = (byte *)(pbVar62 + -1);
            *pbVar62 = (byte)uVar57 | (byte)(uVar57 << 4);
            pbVar62 = (byte *)(pbVar68);
            pbVar71 = (byte *)(pbVar55);
            iVar87 = iVar88;
          } while (pbVar68 != pbVar89 + ~(ulong)(uVar85 - 1));
        }
      }
      else if (bVar99 == 1) {
        pcVar65 = (char *)(lVar70 + (uVar83 - 1));
        if (uVar85 != 0) {
          pcVar64 = (char *)(pcVar65);
          pbVar89 = (byte *)(lVar70 + (ulong)(uVar85 - 1 >> 3));
          uVar57 = ~(uVar85 + 7) & 7;
          do {
            uVar75 = 0;
            if (uVar57 != 7) {
              uVar75 = uVar57 + 1;
            }
            pbVar62 = (byte *)(pbVar89 + -1);
            if (uVar57 != 7) {
              pbVar62 = (byte *)(pbVar89);
            }
            pcVar73 = (char *)(pcVar64 + -1);
            *pcVar64 = -((byte)((int)(uint)*pbVar89 >> (uVar57 & 0x1f)) & 1);
            pcVar64 = (char *)(pcVar73);
            pbVar89 = (byte *)(pbVar62);
            uVar57 = uVar75;
          } while (pcVar73 != pcVar65 + ~(ulong)(uVar85 - 1));
        }
      }
      *(ulong *)(param_2 + 2) = uVar83;
      *(undefined1 *)((long)param_2 + 0x11) = 8;
      *(undefined1 *)((long)param_2 + 0x13) = 8;
      goto LAB_009635ac;
    }
  }
  if (((uVar57 >> 0xe & 1) != 0) && ((*(uint *)(param_1 + 0x164) >> 0xb & 1) == 0)) {
    FUN_0096026c(param_2,*(long *)(param_1 + 0x260) + 1);
    uVar57 = *(uint *)(param_1 + 0x16c);
  }
  if ((uVar57 >> 7 & 1) == 0) {
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 & 0x602000) == 0x2000) {
LAB_00963714:
      bVar99 = *(byte *)(param_1 + 0x2af);
LAB_00963718:
      if (bVar99 != 3) {
        bVar99 = *(byte *)((long)param_2 + 0x11);
        lVar86 = *(long *)(param_1 + 0x260);
        uVar85 = *param_2;
        lVar80 = *(long *)(param_1 + 0x2f0);
        lVar76 = *(long *)(param_1 + 0x2f8);
        uVar75 = *(uint *)(param_1 + 0x2e8);
        lVar70 = lVar80;
        if (((bVar99 < 9) || (lVar70 = lVar76, bVar99 == 0x10)) && (lVar70 != 0)) {
          pbVar89 = (byte *)(lVar86 + 1);
          switch((char)param_2[4]) {
          case '\0':
            if (bVar99 == 2) {
              if (uVar85 != 0) {
                uVar57 = 0;
                pbVar62 = (byte *)(pbVar89);
                do {
                  bVar99 = *pbVar62;
                  uVar57 = uVar57 + 4;
                  uVar58 = bVar99 & 0xc0;
                  uVar69 = bVar99 & 0x30;
                  uVar81 = bVar99 & 3;
                  uVar2 = bVar99 & 0xc;
                  *pbVar62 = *(byte *)(lVar80 + (int)((int)uVar58 >> 4 | uVar58 >> 2 | uVar58 |
                                                     (uint)(bVar99 >> 6))) & 0xc0 |
                             *(byte *)(lVar80 + (int)(uVar81 << 4 | uVar81 << 6 | uVar81 |
                                                     uVar81 << 2)) >> 6 |
                             *(byte *)(lVar80 + (int)((int)uVar69 >> 2 | uVar69 << 2 | uVar69 |
                                                     uVar69 >> 4)) >> 2 & 0x30 |
                             *(byte *)(lVar80 + (int)(uVar2 << 2 | uVar2 << 4 | uVar2 | uVar2 >> 2))
                             >> 4 & 0xc;
                  pbVar62 = (byte *)(pbVar62 + 1);
                } while (uVar57 < uVar85);
                bVar99 = *(byte *)((long)param_2 + 0x11);
                if (bVar99 == 4) goto LAB_00966308;
                if (bVar99 == 8) goto LAB_009663fc;
LAB_00965320:
                if ((bVar99 == 0x10) && (uVar85 != 0)) {
                  do {
                    pbVar62 = (byte *)(pbVar89 + 2);
                    uVar8 = *(undefined2 *)
                             (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[1] >> (uVar75 & 0x1f)) *
                                                 8) + (ulong)*pbVar89 * 2);
                    pbVar89[1] = (byte)uVar8;
                    *pbVar89 = (byte)((ushort)uVar8 >> 8);
                    pbVar89 = (byte *)(pbVar62);
                  } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) * 2 + 3));
                  uVar57 = *(uint *)(param_1 + 0x16c);
                }
                else {
                  uVar57 = *(uint *)(param_1 + 0x16c);
                }
              }
            }
            else if (bVar99 == 4) {
              if (uVar85 != 0) {
LAB_00966308:
                uVar57 = 0;
                do {
                  bVar99 = *pbVar89;
                  uVar57 = uVar57 + 2;
                  uVar75 = bVar99 & 0xf;
                  *pbVar89 = *(byte *)(lVar80 + (int)(bVar99 & 0xf0 | (uint)(bVar99 >> 4))) & 0xf0 |
                             *(byte *)(lVar80 + (int)(uVar75 | uVar75 << 4)) >> 4;
                  pbVar89 = (byte *)(pbVar89 + 1);
                } while (uVar57 < uVar85);
                uVar57 = *(uint *)(param_1 + 0x16c);
              }
            }
            else {
              if (bVar99 != 8) goto LAB_00965320;
              if (uVar85 != 0) {
LAB_009663fc:
                do {
                  pbVar62 = (byte *)(pbVar89 + 1);
                  *pbVar89 = *(byte *)(lVar80 + (ulong)*pbVar89);
                  pbVar89 = (byte *)(pbVar62);
                } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) + 2));
                uVar57 = *(uint *)(param_1 + 0x16c);
              }
            }
            break;
          case '\x02':
            if (bVar99 == 8) {
              if (uVar85 != 0) {
                do {
                  pbVar62 = (byte *)(pbVar89 + 3);
                  *pbVar89 = *(byte *)(lVar80 + (ulong)*pbVar89);
                  pbVar89[1] = *(byte *)(lVar80 + (ulong)pbVar89[1]);
                  pbVar89[2] = *(byte *)(lVar80 + (ulong)pbVar89[2]);
                  pbVar89 = (byte *)(pbVar62);
                } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) * 3 + 4));
                uVar57 = *(uint *)(param_1 + 0x16c);
              }
            }
            else if (uVar85 != 0) {
              do {
                pbVar62 = (byte *)(pbVar89 + 6);
                uVar8 = *(undefined2 *)
                         (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[1] >> (uVar75 & 0x1f)) * 8) +
                         (ulong)*pbVar89 * 2);
                pbVar89[1] = (byte)uVar8;
                *pbVar89 = (byte)((ushort)uVar8 >> 8);
                uVar8 = *(undefined2 *)
                         (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[3] >> (uVar75 & 0x1f)) * 8) +
                         (ulong)pbVar89[2] * 2);
                pbVar89[3] = (byte)uVar8;
                pbVar89[2] = (byte)((ushort)uVar8 >> 8);
                uVar8 = *(undefined2 *)
                         (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[5] >> (uVar75 & 0x1f)) * 8) +
                         (ulong)pbVar89[4] * 2);
                pbVar89[5] = (byte)uVar8;
                pbVar89[4] = (byte)((ushort)uVar8 >> 8);
                pbVar89 = (byte *)(pbVar62);
              } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) * 6 + 7));
              uVar57 = *(uint *)(param_1 + 0x16c);
            }
            break;
          case '\x04':
            if (bVar99 == 8) {
              if (uVar85 != 0) {
                do {
                  pbVar62 = (byte *)(pbVar89 + 2);
                  *pbVar89 = *(byte *)(lVar80 + (ulong)*pbVar89);
                  pbVar89 = (byte *)(pbVar62);
                } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) * 2 + 3));
                uVar57 = *(uint *)(param_1 + 0x16c);
              }
            }
            else if (uVar85 != 0) {
              do {
                pbVar62 = (byte *)(pbVar89 + 4);
                uVar8 = *(undefined2 *)
                         (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[1] >> (uVar75 & 0x1f)) * 8) +
                         (ulong)*pbVar89 * 2);
                pbVar89[1] = (byte)uVar8;
                *pbVar89 = (byte)((ushort)uVar8 >> 8);
                pbVar89 = (byte *)(pbVar62);
              } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) * 4 + 5));
              uVar57 = *(uint *)(param_1 + 0x16c);
            }
            break;
          case '\x06':
            if (bVar99 == 8) {
              if (uVar85 != 0) {
                do {
                  pbVar62 = (byte *)(pbVar89 + 4);
                  *pbVar89 = *(byte *)(lVar80 + (ulong)*pbVar89);
                  pbVar89[1] = *(byte *)(lVar80 + (ulong)pbVar89[1]);
                  pbVar89[2] = *(byte *)(lVar80 + (ulong)pbVar89[2]);
                  pbVar89 = (byte *)(pbVar62);
                } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) * 4 + 5));
                uVar57 = *(uint *)(param_1 + 0x16c);
              }
            }
            else if (uVar85 != 0) {
              do {
                pbVar62 = (byte *)(pbVar89 + 8);
                uVar8 = *(undefined2 *)
                         (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[1] >> (uVar75 & 0x1f)) * 8) +
                         (ulong)*pbVar89 * 2);
                pbVar89[1] = (byte)uVar8;
                *pbVar89 = (byte)((ushort)uVar8 >> 8);
                uVar8 = *(undefined2 *)
                         (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[3] >> (uVar75 & 0x1f)) * 8) +
                         (ulong)pbVar89[2] * 2);
                pbVar89[3] = (byte)uVar8;
                pbVar89[2] = (byte)((ushort)uVar8 >> 8);
                uVar8 = *(undefined2 *)
                         (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[5] >> (uVar75 & 0x1f)) * 8) +
                         (ulong)pbVar89[4] * 2);
                pbVar89[5] = (byte)uVar8;
                pbVar89[4] = (byte)((ushort)uVar8 >> 8);
                pbVar89 = (byte *)(pbVar62);
              } while (pbVar62 != (byte *)(lVar86 + (ulong)(uVar85 - 1) * 8 + 9));
              uVar57 = *(uint *)(param_1 + 0x16c);
            }
          }
        }
      }
    }
  }
  else {
    FUN_00960480(*param_2,(char)param_2[4],(char *)((long)param_2 + 0x11),(byte *)(*(long *)(param_1 + 0x260) + 1),
                 param_1);
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 & 0x602000) == 0x2000) {
      if ((uVar57 >> 7 & 1) == 0) goto LAB_00963714;
      if ((*(short *)(param_1 + 0x2a8) == 0) &&
         (bVar99 = *(byte *)(param_1 + 0x2af), (bVar99 >> 2 & 1) == 0)) goto LAB_00963718;
    }
  }
  if (((uVar57 & 0x40080) == 0x40080) && ((param_2[4] & 0xfd) == 4)) {
    png_do_strip_channel(param_2,*(long *)(param_1 + 0x260) + 1,0);
  }
  uVar57 = *(uint *)(param_1 + 0x16c);
  if (((uVar57 >> 0x17 & 1) == 0) || (bVar99 = (byte)param_2[4], (bVar99 >> 2 & 1) == 0)) {
LAB_00963620:
    if ((uVar57 >> 0x1a & 1) != 0) goto LAB_009639e4;
joined_r0x00963de4:
    if (((uVar57 >> 10 & 1) == 0) ||
       (lVar70 = *(long *)(param_1 + 0x260), *(char *)((long)param_2 + 0x11) != '\x10'))
    goto LAB_00963628;
    puVar60 = (undefined8 *)(lVar70 + 1);
    puVar1 = (undefined8 *)((long)puVar60 + *(long *)(param_2 + 2));
    if ((void *)puVar60 < (void *)puVar1) {
      puVar78 = (undefined1 *)((long)puVar1 + (-2 - lVar70));
      uVar77 = (ulong)puVar78 >> 1;
      uVar83 = uVar77 + 1;
      if (((void *)puVar60 < (undefined8 *)(lVar70 + uVar83 * 2 + 1) &&
           (void *)puVar60 < (undefined8 *)(lVar70 + uVar77 + 2)) || (uVar83 < 0x10)) {
        puVar67 = (undefined8 *)(puVar60);
        do {
          puVar59 = (undefined8 *)((long)puVar60 + 2);
          *(undefined1 *)puVar67 = *(undefined1 *)puVar60;
          puVar60 = (undefined8 *)(puVar59);
          puVar67 = (undefined8 *)((long)puVar67 + 1);
        } while ((void *)puVar59 < (void *)puVar1);
      }
      else {
        uVar77 = (uVar77 - 0x10 >> 4) + 1;
        if ((void *)puVar78 < (undefined1 *)0x20) {
          puVar67 = (undefined8 *)(puVar60);
        }
        else {
          uVar66 = 0;
          puVar67 = (undefined8 *)(puVar60);
          puVar59 = (undefined8 *)(puVar60);
          do {
            uVar90 = *(undefined1 *)puVar59;
            puVar15 = (undefined1 *)((long)puVar59 + 2);
            puVar16 = (undefined1 *)((long)puVar59 + 4);
            puVar17 = (undefined1 *)((long)puVar59 + 6);
            puVar24 = (undefined8 *)(puVar59 + 1);
            puVar78 = (undefined1 *)((long)puVar59 + 10);
            puVar18 = (undefined1 *)((long)puVar59 + 0xc);
            puVar19 = (undefined1 *)((long)puVar59 + 0xe);
            puVar25 = (undefined8 *)(puVar59 + 2);
            puVar20 = (undefined1 *)((long)puVar59 + 0x12);
            puVar21 = (undefined1 *)((long)puVar59 + 0x14);
            puVar22 = (undefined1 *)((long)puVar59 + 0x16);
            puVar26 = (undefined8 *)(puVar59 + 3);
            puVar23 = (undefined1 *)((long)puVar59 + 0x1a);
            puVar61 = (undefined1 *)((long)puVar59 + 0x1c);
            puVar63 = (undefined1 *)((long)puVar59 + 0x1e);
            puVar59 = (undefined8 *)(puVar59 + 4);
            uVar66 = uVar66 + 1;
            uVar13 = (decltype(uVar13))CONCAT17(*puVar19,CONCAT16(*puVar18,CONCAT15(*puVar78,CONCAT14(*(undefined1 *)
                                                                                     puVar24,
                                                  CONCAT13(*puVar17,CONCAT12(*puVar16,CONCAT11(*
                                                  puVar15,uVar90)))))));
            LIFT_LANE(auVar98, 8, 1) = *(undefined1 *)puVar25;
            LIFT_LANE(auVar98, 0, 8) = uVar13;
            LIFT_LANE(auVar98, 9, 1) = *puVar20;
            LIFT_LANE(auVar98, 10, 1) = *puVar21;
            LIFT_LANE(auVar98, 0xb, 1) = *puVar22;
            LIFT_LANE(auVar98, 0xc, 1) = *(undefined1 *)puVar26;
            LIFT_LANE(auVar98, 0xd, 1) = *puVar23;
            LIFT_LANE(auVar98, 0xe, 1) = *puVar61;
            LIFT_LANE(auVar98, 0xf, 1) = *puVar63;
            puVar67[1] = (undefined8)(LIFT_LANE(auVar98, 8, 8));
            *puVar67 = (undefined8)(uVar13);
            puVar67 = (undefined8 *)(puVar67 + 2);
          } while (uVar66 < uVar77);
          puVar67 = (undefined8 *)(puVar60 + uVar77 * 2);
          puVar60 = (undefined8 *)(puVar67 + uVar77 * 2);
          if (uVar77 * 0x10 == uVar83) goto LAB_009639b8;
        }
        do {
          puVar59 = (undefined8 *)((long)puVar60 + 2);
          *(undefined1 *)puVar67 = *(undefined1 *)puVar60;
          puVar60 = (undefined8 *)(puVar59);
          puVar67 = (undefined8 *)((long)puVar67 + 1);
        } while ((void *)puVar59 < (void *)puVar1);
      }
    }
LAB_009639b8:
    *(undefined1 *)((long)param_2 + 0x11) = 8;
    *(byte *)((long)param_2 + 0x13) = *(byte *)((long)param_2 + 0x12) << 3;
    *(ulong *)(param_2 + 2) = (ulong)((uint)*(byte *)((long)param_2 + 0x12) * *param_2);
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 >> 6 & 1) != 0) goto LAB_009638c0;
LAB_0096362c:
    if ((uVar57 >> 9 & 1) == 0) goto LAB_00963630;
LAB_00963e04:
    if ((*(char *)((long)param_2 + 0x11) != '\b') || ((char)param_2[4] == '\x03'))
    goto LAB_00963630;
    lVar70 = *(long *)(param_2 + 2);
    puVar78 = (undefined1 *)(*(long *)(param_1 + 0x260) + lVar70 + 1);
    puVar63 = (undefined1 *)(puVar78 + lVar70);
    if ((void *)puVar78 < (void *)puVar63) {
      do {
        puVar78 = (undefined1 *)(puVar78 + -1);
        uVar90 = *puVar78;
        puVar63[-1] = uVar90;
        puVar63 = (undefined1 *)(puVar63 + -2);
        *puVar63 = uVar90;
      } while ((void *)puVar78 < (void *)puVar63);
      lVar70 = *(long *)(param_2 + 2);
    }
    *(undefined1 *)((long)param_2 + 0x11) = 0x10;
    *(char *)((long)param_2 + 0x13) = *(char *)((long)param_2 + 0x12) << 4;
    *(long *)(param_2 + 2) = lVar70 << 1;
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 >> 0xe & 1) != 0) goto LAB_00963634;
LAB_0096363c:
    if ((uVar57 >> 5 & 1) == 0) goto LAB_00963640;
LAB_00963e78:
    png_do_invert(param_2,*(long *)(param_1 + 0x260) + 1);
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 >> 0x13 & 1) != 0) goto LAB_00963f7c;
joined_r0x00963fec:
    if ((uVar57 >> 3 & 1) == 0) goto switchD_00963f78_caseD_3;
    bVar99 = (byte)param_2[4];
    uVar85 = (uint)(ulong)bVar99;
    pbVar89 = (byte *)(*(long *)(param_1 + 0x260) + 1);
    if (bVar99 != 3) {
      uVar75 = (uint)*(byte *)((long)param_2 + 0x11);
      if ((bVar99 >> 1 & 1) != 0) goto LAB_0096434c;
LAB_00963eb0:
      uVar58 = 2;
      lVar70 = 1;
      local_10[0] = uVar75 - *(byte *)(param_1 + 0x328);
      if ((uVar85 >> 2 & 1) != 0) goto LAB_00963ecc;
LAB_00964380:
      uVar58 = (uint)lVar70;
      if (((int)local_10[0] < (int)uVar75) && (0 < (int)local_10[0])) goto LAB_00963ef8;
      local_10[0] = 0;
      if (uVar58 < 2) goto switchD_00963f78_caseD_3;
      bVar14 = false;
      goto LAB_00963f04;
    }
    if ((uVar57 >> 2 & 1) != 0) goto LAB_00964180;
LAB_00964160:
    if (-1 < *(int *)(param_1 + 0x2a4)) {
      png_do_check_palette_indexes(param_1,param_2);
    }
  }
  else {
    uVar85 = *param_2;
    lVar70 = *(long *)(param_1 + 0x260) + 1;
    if (*(char *)((long)param_2 + 0x11) == '\b') {
      lVar76 = *(long *)(param_1 + 0x300);
      if (lVar76 == 0) goto LAB_00964318;
      lVar80 = 3;
      if ((bVar99 & 2) == 0) {
        lVar80 = 1;
      }
      pbVar89 = (byte *)(lVar70 + lVar80);
      lVar70 = 4;
      if ((bVar99 & 2) == 0) {
        lVar70 = 2;
      }
      if (uVar85 == 0) goto LAB_00963620;
      do {
        uVar85 = uVar85 - 1;
        *pbVar89 = *(byte *)(lVar76 + (ulong)*pbVar89);
        pbVar89 = (byte *)(pbVar89 + lVar70);
      } while (uVar85 != 0);
      uVar57 = *(uint *)(param_1 + 0x16c);
    }
    else {
      if (*(char *)((long)param_2 + 0x11) == '\x10') {
        lVar76 = *(long *)(param_1 + 0x310);
        uVar75 = *(uint *)(param_1 + 0x2e8);
        if (lVar76 != 0) {
          lVar80 = 6;
          if ((bVar99 & 2) == 0) {
            lVar80 = 2;
          }
          lVar86 = 8;
          if ((bVar99 & 2) == 0) {
            lVar86 = 4;
          }
          pbVar89 = (byte *)(lVar70 + lVar80);
          if (uVar85 != 0) {
            do {
              uVar85 = uVar85 - 1;
              uVar8 = *(undefined2 *)
                       (*(long *)(lVar76 + (long)((int)(uint)(ulong)pbVar89[1] >> (uVar75 & 0x1f)) * 8) +
                       (ulong)*pbVar89 * 2);
              pbVar89[1] = (byte)uVar8;
              *pbVar89 = (byte)((ushort)uVar8 >> 8);
              pbVar89 = (byte *)(pbVar89 + lVar86);
            } while (uVar85 != 0);
            uVar57 = *(uint *)(param_1 + 0x16c);
            goto LAB_0096432c;
          }
          goto LAB_00963620;
        }
      }
LAB_00964318:
      png_warning(param_1,"png_do_encode_alpha: unexpected call");
      uVar57 = *(uint *)(param_1 + 0x16c);
    }
LAB_0096432c:
    if ((uVar57 >> 0x1a & 1) == 0) goto joined_r0x00963de4;
LAB_009639e4:
    lVar70 = *(long *)(param_1 + 0x260);
    if (*(char *)((long)param_2 + 0x11) == '\x10') {
      pbVar89 = (byte *)(lVar70 + 1);
      pbVar62 = (byte *)(pbVar89 + *(long *)(param_2 + 2));
      if (pbVar89 < pbVar62) {
        uVar77 = (ulong)(pbVar62 + (-2 - lVar70)) >> 1;
        uVar83 = uVar77 + 1;
        if ((pbVar89 < (byte *)(lVar70 + uVar83 * 2 + 1) && pbVar89 < (byte *)(lVar70 + uVar77 + 2))
           || (uVar83 < 0x10)) {
          pbVar71 = (byte *)(pbVar89);
          do {
            pbVar55 = (byte *)(pbVar89 + 2);
            *pbVar71 = *pbVar89 +
                       (char)((((uint)(ulong)pbVar89[1] - (uint)*pbVar89) + 0x80) * 0xffff >> 0x18);
            pbVar89 = (byte *)(pbVar55);
            pbVar71 = (byte *)(pbVar71 + 1);
          } while (pbVar55 < pbVar62);
        }
        else {
          uVar77 = (uVar77 - 0xf >> 4) + 1;
          if (pbVar62 + (-2 - lVar70) < (byte *)0x1e) {
            pbVar71 = (byte *)(pbVar89);
          }
          else {
            uVar66 = 0;
            pbVar71 = (byte *)(pbVar89);
            pbVar55 = (byte *)(pbVar89);
            do {
              bVar99 = *pbVar55;
              pbVar27 = (byte *)(pbVar55 + 1);
              bVar102 = pbVar55[2];
              pbVar28 = (byte *)(pbVar55 + 3);
              pbVar29 = (byte *)(pbVar55 + 4);
              pbVar30 = (byte *)(pbVar55 + 5);
              pbVar31 = (byte *)(pbVar55 + 6);
              pbVar32 = (byte *)(pbVar55 + 7);
              pbVar33 = (byte *)(pbVar55 + 8);
              pbVar68 = (byte *)(pbVar55 + 9);
              pbVar34 = (byte *)(pbVar55 + 10);
              pbVar35 = (byte *)(pbVar55 + 0xb);
              pbVar36 = (byte *)(pbVar55 + 0xc);
              pbVar37 = (byte *)(pbVar55 + 0xd);
              pbVar38 = (byte *)(pbVar55 + 0xe);
              pbVar39 = (byte *)(pbVar55 + 0xf);
              pbVar40 = (byte *)(pbVar55 + 0x10);
              pbVar41 = (byte *)(pbVar55 + 0x11);
              bVar103 = pbVar55[0x12];
              pbVar42 = (byte *)(pbVar55 + 0x13);
              pbVar43 = (byte *)(pbVar55 + 0x14);
              pbVar44 = (byte *)(pbVar55 + 0x15);
              pbVar45 = (byte *)(pbVar55 + 0x16);
              pbVar46 = (byte *)(pbVar55 + 0x17);
              pbVar47 = (byte *)(pbVar55 + 0x18);
              pbVar48 = (byte *)(pbVar55 + 0x19);
              pbVar49 = (byte *)(pbVar55 + 0x1a);
              pbVar50 = (byte *)(pbVar55 + 0x1b);
              pbVar51 = (byte *)(pbVar55 + 0x1c);
              pbVar52 = (byte *)(pbVar55 + 0x1d);
              pbVar53 = (byte *)(pbVar55 + 0x1e);
              pbVar54 = (byte *)(pbVar55 + 0x1f);
              pbVar55 = (byte *)(pbVar55 + 0x20);
              uVar66 = uVar66 + 1;
              LIFT_LANE(auVar93, 0, 8) =
                   CONCAT17(*pbVar38 +
                            (char)((((uint)*pbVar39 - (uint)*pbVar38) + 0x80) * 0xffff >> 0x18),
                            CONCAT16(*pbVar36 +
                                     (char)((((uint)*pbVar37 - (uint)*pbVar36) + 0x80) * 0xffff >>
                                           0x18),
                                     CONCAT15(*pbVar34 +
                                              (char)((((uint)*pbVar35 - (uint)*pbVar34) + 0x80) *
                                                     0xffff >> 0x18),
                                              CONCAT14(*pbVar33 +
                                                       (char)((((CONCAT12(*pbVar35,(ushort)*pbVar68)
                                                                & 0xffff) - (uint)*pbVar33) + 0x80)
                                                              * 0xffff >> 0x18),
                                                       CONCAT13(*pbVar31 +
                                                                (char)((((uint)*pbVar32 -
                                                                        (uint)*pbVar31) + 0x80) *
                                                                       0xffff >> 0x18),
                                                                CONCAT12(*pbVar29 +
                                                                         (char)((((uint)*pbVar30 -
                                                                                 (uint)*pbVar29) +
                                                                                0x80) * 0xffff >>
                                                                               0x18),
                                                                         CONCAT11(bVar102 + (char)((
                                                  ((uint)*pbVar28 - (uint)bVar102) + 0x80) * 0xffff
                                                  >> 0x18),bVar99 + (char)((((uint)*pbVar27 -
                                                                            (CONCAT12(bVar102,(
                                                  ushort)bVar99) & 0xffff)) + 0x80) * 0xffff >> 0x18
                                                  ))))))));
              LIFT_LANE(auVar93, 8, 1) = *pbVar40 +
                           (char)((((CONCAT12(*pbVar42,(ushort)*pbVar41) & 0xffff) -
                                   (CONCAT12(bVar103,(ushort)*pbVar40) & 0xffff)) + 0x80) * 0xffff
                                 >> 0x18);
              LIFT_LANE(auVar93, 9, 1) = bVar103 + (char)((((uint)*pbVar42 - (uint)bVar103) + 0x80) * 0xffff >>
                                           0x18);
              LIFT_LANE(auVar93, 10, 1) = *pbVar43 +
                            (char)((((uint)*pbVar44 - (uint)*pbVar43) + 0x80) * 0xffff >> 0x18);
              LIFT_LANE(auVar93, 0xb, 1) = *pbVar45 +
                             (char)((((uint)*pbVar46 - (uint)*pbVar45) + 0x80) * 0xffff >> 0x18);
              LIFT_LANE(auVar93, 0xc, 1) = *pbVar47 +
                             (char)((((uint)*pbVar48 - (uint)*pbVar47) + 0x80) * 0xffff >> 0x18);
              LIFT_LANE(auVar93, 0xd, 1) = *pbVar49 +
                             (char)((((uint)*pbVar50 - (uint)*pbVar49) + 0x80) * 0xffff >> 0x18);
              LIFT_LANE(auVar93, 0xe, 1) = *pbVar51 +
                             (char)((((uint)*pbVar52 - (uint)*pbVar51) + 0x80) * 0xffff >> 0x18);
              LIFT_LANE(auVar93, 0xf, 1) = *pbVar53 +
                             (char)((((uint)*pbVar54 - (uint)*pbVar53) + 0x80) * 0xffff >> 0x18);
              *(long *)(pbVar71 + 8) = LIFT_LANE(auVar93, 8, 8);
              *(undefined8 *)pbVar71 = LIFT_LANE(auVar93, 0, 8);
              pbVar71 = (byte *)(pbVar71 + 0x10);
            } while (uVar66 < uVar77);
            pbVar71 = (byte *)(pbVar89 + uVar77 * 0x10);
            pbVar89 = (byte *)(pbVar89 + uVar77 * 0x20);
            if (uVar77 * 0x10 == uVar83) goto LAB_00963dc0;
          }
          *pbVar71 = *pbVar89 +
                     (char)((((uint)(ulong)pbVar89[1] - (uint)*pbVar89) + 0x80) * 0xffff >> 0x18);
          if (((((((pbVar89 + 2 < pbVar62) &&
                  (pbVar71[1] = pbVar89[2] +
                                (char)((((uint)(ulong)pbVar89[3] - (uint)(ulong)pbVar89[2]) + 0x80) * 0xffff >>
                                      0x18), pbVar89 + 4 < pbVar62)) &&
                 (pbVar71[2] = pbVar89[4] +
                               (char)((((uint)(ulong)pbVar89[5] - (uint)(ulong)pbVar89[4]) + 0x80) * 0xffff >>
                                     0x18), pbVar89 + 6 < pbVar62)) &&
                ((pbVar71[3] = pbVar89[6] +
                               (char)((((uint)(ulong)pbVar89[7] - (uint)(ulong)pbVar89[6]) + 0x80) * 0xffff >>
                                     0x18), pbVar89 + 8 < pbVar62 &&
                 (pbVar71[4] = pbVar89[8] +
                               (char)((((uint)(ulong)pbVar89[9] - (uint)(ulong)pbVar89[8]) + 0x80) * 0xffff >>
                                     0x18), pbVar89 + 10 < pbVar62)))) &&
               (pbVar71[5] = pbVar89[10] +
                             (char)((((uint)(ulong)pbVar89[0xb] - (uint)(ulong)pbVar89[10]) + 0x80) * 0xffff >>
                                   0x18), pbVar89 + 0xc < pbVar62)) &&
              (((pbVar71[6] = pbVar89[0xc] +
                              (char)((((uint)(ulong)pbVar89[0xd] - (uint)(ulong)pbVar89[0xc]) + 0x80) * 0xffff >>
                                    0x18), pbVar89 + 0xe < pbVar62 &&
                (pbVar71[7] = pbVar89[0xe] +
                              (char)((((uint)(ulong)pbVar89[0xf] - (uint)(ulong)pbVar89[0xe]) + 0x80) * 0xffff >>
                                    0x18), pbVar89 + 0x10 < pbVar62)) &&
               ((pbVar71[8] = pbVar89[0x10] +
                              (char)((((uint)(ulong)pbVar89[0x11] - (uint)(ulong)pbVar89[0x10]) + 0x80) * 0xffff
                                    >> 0x18), pbVar89 + 0x12 < pbVar62 &&
                (((pbVar71[9] = pbVar89[0x12] +
                                (char)((((uint)(ulong)pbVar89[0x13] - (uint)(ulong)pbVar89[0x12]) + 0x80) * 0xffff
                                      >> 0x18), pbVar89 + 0x14 < pbVar62 &&
                  (pbVar71[10] = pbVar89[0x14] +
                                 (char)((((uint)(ulong)pbVar89[0x15] - (uint)(ulong)pbVar89[0x14]) + 0x80) *
                                        0xffff >> 0x18), pbVar89 + 0x16 < pbVar62)) &&
                 (pbVar71[0xb] = pbVar89[0x16] +
                                 (char)((((uint)(ulong)pbVar89[0x17] - (uint)(ulong)pbVar89[0x16]) + 0x80) *
                                        0xffff >> 0x18), pbVar89 + 0x18 < pbVar62)))))))) &&
             ((pbVar71[0xc] = pbVar89[0x18] +
                              (char)((((uint)(ulong)pbVar89[0x19] - (uint)(ulong)pbVar89[0x18]) + 0x80) * 0xffff
                                    >> 0x18), pbVar89 + 0x1a < pbVar62 &&
              (pbVar71[0xd] = pbVar89[0x1a] +
                              (char)((((uint)(ulong)pbVar89[0x1b] - (uint)(ulong)pbVar89[0x1a]) + 0x80) * 0xffff
                                    >> 0x18), pbVar89 + 0x1c < pbVar62)))) {
            pbVar71[0xe] = pbVar89[0x1c] +
                           (char)((((uint)(ulong)pbVar89[0x1d] - (uint)(ulong)pbVar89[0x1c]) + 0x80) * 0xffff >>
                                 0x18);
          }
        }
      }
LAB_00963dc0:
      *(undefined1 *)((long)param_2 + 0x11) = 8;
      *(byte *)((long)param_2 + 0x13) = *(byte *)((long)param_2 + 0x12) << 3;
      *(ulong *)(param_2 + 2) = (ulong)((uint)*(byte *)((long)param_2 + 0x12) * *param_2);
      uVar57 = *(uint *)(param_1 + 0x16c);
      goto joined_r0x00963de4;
    }
LAB_00963628:
    if ((uVar57 >> 6 & 1) == 0) goto LAB_0096362c;
LAB_009638c0:
    lVar76 = *(long *)(param_1 + 0x260);
    lVar80 = *(long *)(param_1 + 0x3c0);
    lVar70 = *(long *)(param_1 + 0x3c8);
    uVar57 = *param_2;
    if (*(char *)((long)param_2 + 0x11) == '\b') {
      cVar74 = (char)param_2[4];
      pbVar89 = (byte *)(lVar76 + 1);
      if (cVar74 == '\x02') {
        if (lVar80 != 0) {
          if (uVar57 != 0) {
            pbVar62 = (byte *)(pbVar89);
            do {
              pbVar71 = (byte *)(pbVar89 + 3);
              *pbVar62 = *(byte *)(lVar80 + (int)(((int)(uint)*pbVar89 >> 3) << 10 |
                                                  ((int)(uint)(ulong)pbVar89[1] >> 3) << 5 |
                                                 (uint)(pbVar89[2] >> 3)));
              pbVar89 = (byte *)(pbVar71);
              pbVar62 = (byte *)(pbVar62 + 1);
            } while (pbVar71 != (byte *)(lVar76 + (ulong)(uVar57 - 1) * 3 + 4));
            goto LAB_00965568;
          }
LAB_0096570c:
          *(undefined1 *)((long)param_2 + 0x13) = 8;
          *(undefined1 *)(param_2 + 4) = 3;
          *(undefined1 *)((long)param_2 + 0x12) = 1;
          bVar99 = 8;
LAB_00965720:
          uVar83 = (ulong)uVar57 * (ulong)(bVar99 >> 3);
          *(ulong *)(param_2 + 2) = uVar83;
          goto LAB_009638e0;
        }
        goto LAB_009638dc;
      }
      if (cVar74 == '\x06') {
        if (lVar80 == 0) goto LAB_009638dc;
        if (uVar57 == 0) goto LAB_0096570c;
        pbVar62 = (byte *)(pbVar89);
        do {
          pbVar71 = (byte *)(pbVar89 + 4);
          *pbVar62 = *(byte *)(lVar80 + (int)(((int)(uint)(ulong)pbVar89[1] >> 3) << 5 |
                                              ((int)(uint)*pbVar89 >> 3) << 10 |
                                             (uint)(pbVar89[2] >> 3)));
          pbVar89 = (byte *)(pbVar71);
          pbVar62 = (byte *)(pbVar62 + 1);
        } while (pbVar71 != (byte *)(lVar76 + (ulong)(uVar57 - 1) * 4 + 5));
LAB_00965568:
        bVar99 = *(byte *)((long)param_2 + 0x11);
        *(byte *)((long)param_2 + 0x13) = bVar99;
        *(undefined1 *)(param_2 + 4) = 3;
        *(undefined1 *)((long)param_2 + 0x12) = 1;
        if (6 < bVar99 && bVar99 != 7) goto LAB_00965720;
        uVar83 = (ulong)uVar57 * (ulong)(uint)(ulong)bVar99 + 7 >> 3;
        *(ulong *)(param_2 + 2) = uVar83;
      }
      else {
        if (((cVar74 != '\x03') || (lVar70 == 0)) || (uVar57 == 0)) goto LAB_009638dc;
        do {
          pbVar62 = (byte *)(pbVar89 + 1);
          *pbVar89 = *(byte *)(lVar70 + (ulong)*pbVar89);
          pbVar89 = (byte *)(pbVar62);
        } while (pbVar62 != (byte *)(lVar76 + (ulong)(uVar57 - 1) + 2));
        uVar83 = *(ulong *)(param_2 + 2);
      }
    }
    else {
LAB_009638dc:
      uVar83 = *(ulong *)(param_2 + 2);
    }
LAB_009638e0:
    if (uVar83 == 0) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"png_do_quantize returned rowbytes=0");
    }
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 >> 9 & 1) != 0) goto LAB_00963e04;
LAB_00963630:
    if ((uVar57 >> 0xe & 1) == 0) goto LAB_0096363c;
LAB_00963634:
    if ((*(uint *)(param_1 + 0x164) >> 0xb & 1) == 0) goto LAB_0096363c;
    FUN_0096026c(param_2,*(long *)(param_1 + 0x260) + 1);
    uVar57 = *(uint *)(param_1 + 0x16c);
    if ((uVar57 >> 5 & 1) != 0) goto LAB_00963e78;
LAB_00963640:
    if ((uVar57 >> 0x13 & 1) == 0) goto joined_r0x00963fec;
LAB_00963f7c:
    uVar85 = *param_2;
    pbVar89 = (byte *)(*(long *)(param_1 + 0x260) + 1);
    if ((char)param_2[4] != '\x06') {
      if ((char)param_2[4] != '\x04') goto joined_r0x00963fec;
      uVar75 = (uint)*(byte *)((long)param_2 + 0x11);
      pbVar62 = (byte *)(pbVar89 + *(long *)(param_2 + 2));
      if (uVar75 == 8) {
        if (uVar85 == 0) goto LAB_00965e34;
        pbVar89 = (byte *)(pbVar62);
        do {
          pbVar71 = (byte *)(pbVar89 + -2);
          pbVar89[-1] = ~pbVar89[-1];
          pbVar89 = (byte *)(pbVar71);
        } while (pbVar71 != pbVar62 + (ulong)(uVar85 - 1) * -2 + -2);
        uVar57 = *(uint *)(param_1 + 0x16c);
        goto joined_r0x00963fec;
      }
      if (uVar85 != 0) {
        pbVar89 = (byte *)(pbVar62);
        do {
          pbVar71 = (byte *)(pbVar89 + -4);
          pbVar89[-1] = ~pbVar89[-1];
          pbVar89[-2] = ~pbVar89[-2];
          pbVar89 = (byte *)(pbVar71);
        } while (pbVar71 != pbVar62 + (ulong)(uVar85 - 1) * -4 + -4);
        uVar57 = *(uint *)(param_1 + 0x16c);
        goto joined_r0x00963fec;
      }
LAB_00965e34:
      if ((uVar57 >> 3 & 1) == 0) goto switchD_00963f78_caseD_3;
      uVar85 = 4;
      goto LAB_00963eb0;
    }
    uVar75 = (uint)*(byte *)((long)param_2 + 0x11);
    pbVar62 = (byte *)(pbVar89 + *(long *)(param_2 + 2));
    if (uVar75 == 8) {
      if (uVar85 != 0) {
        pbVar89 = (byte *)(pbVar62);
        do {
          pbVar71 = (byte *)(pbVar89 + -4);
          pbVar89[-1] = ~pbVar89[-1];
          pbVar89 = (byte *)(pbVar71);
        } while (pbVar71 != pbVar62 + (ulong)(uVar85 - 1) * -4 + -4);
        uVar57 = *(uint *)(param_1 + 0x16c);
        goto joined_r0x00963fec;
      }
    }
    else if (uVar85 != 0) {
      pbVar89 = (byte *)(pbVar62);
      do {
        pbVar71 = (byte *)(pbVar89 + -8);
        pbVar89[-1] = ~pbVar89[-1];
        pbVar89[-2] = ~pbVar89[-2];
        pbVar89 = (byte *)(pbVar71);
      } while (pbVar71 != pbVar62 + (ulong)(uVar85 - 1) * -8 + -8);
      uVar57 = *(uint *)(param_1 + 0x16c);
      goto joined_r0x00963fec;
    }
    uVar85 = 6;
    if ((uVar57 >> 3 & 1) == 0) goto switchD_00963f78_caseD_3;
LAB_0096434c:
    uVar58 = 4;
    local_10[0] = uVar75 - *(byte *)(param_1 + 0x325);
    local_10[1] = uVar75 - *(byte *)(param_1 + 0x326);
    local_10[2] = uVar75 - *(byte *)(param_1 + 0x327);
    lVar70 = 3;
    if ((uVar85 >> 2 & 1) == 0) goto LAB_00964380;
LAB_00963ecc:
    local_10[lVar70] = uVar75 - *(byte *)(param_1 + 0x329);
    if (((int)local_10[0] < (int)uVar75) && (0 < (int)local_10[0])) {
LAB_00963ef8:
      bVar14 = true;
      if (1 < uVar58) goto LAB_00963f04;
    }
    else {
      local_10[0] = 0;
      bVar14 = false;
LAB_00963f04:
      if (((int)local_10[1] < 1) || ((int)uVar75 <= (int)local_10[1])) {
        local_10[1] = 0;
        if (2 < uVar58) goto LAB_00963f24;
joined_r0x00964490:
        if (!bVar14) goto switchD_00963f78_caseD_3;
      }
      else {
        bVar14 = true;
        if (2 < uVar58) {
LAB_00963f24:
          if (((int)local_10[2] < 1) || ((int)uVar75 <= (int)local_10[2])) {
            local_10[2] = 0;
            if (uVar58 != 4) goto joined_r0x00964490;
          }
          else {
            bVar14 = true;
            if (uVar58 != 4) goto LAB_00963f58;
          }
          if (((int)local_10[3] < 1) || ((int)uVar75 <= (int)local_10[3])) {
            local_10[3] = 0;
            goto joined_r0x00964490;
          }
        }
      }
    }
LAB_00963f58:
    switch(uVar75) {
    case 2:
      pbVar62 = (byte *)(pbVar89 + *(long *)(param_2 + 2));
      if (pbVar89 < pbVar62) {
        pbVar71 = (byte *)(pbVar89 + 1);
        pbVar68 = (byte *)(pbVar62 + (1 - (long)pbVar71));
        pbVar55 = (byte *)(pbVar68);
        if ((byte *)(-(long)pbVar89 & 0xfU) < pbVar68) {
          pbVar55 = (byte *)(-(long)pbVar89 & 0xfU);
        }
        if (pbVar68 < (byte *)0x11) {
          pbVar55 = (byte *)(pbVar68);
        }
        if (pbVar55 == (byte *)0x0) {
          pbVar34 = (byte *)(pbVar89);
        }
        else {
          *pbVar89 = *pbVar89 >> 1 & 0x55;
          pbVar34 = (byte *)(pbVar71);
          if (pbVar55 != (byte *)0x1) {
            pbVar34 = (byte *)(pbVar89 + 2);
            pbVar89[1] = pbVar89[1] >> 1 & 0x55;
            if (pbVar55 != (byte *)0x2) {
              pbVar34 = (byte *)(pbVar89 + 3);
              pbVar89[2] = pbVar89[2] >> 1 & 0x55;
              if (pbVar55 != (byte *)0x3) {
                pbVar34 = (byte *)(pbVar89 + 4);
                pbVar89[3] = pbVar89[3] >> 1 & 0x55;
                if (pbVar55 != (byte *)0x4) {
                  pbVar34 = (byte *)(pbVar89 + 5);
                  pbVar89[4] = pbVar89[4] >> 1 & 0x55;
                  if (pbVar55 != (byte *)0x5) {
                    pbVar34 = (byte *)(pbVar89 + 6);
                    pbVar89[5] = pbVar89[5] >> 1 & 0x55;
                    if (pbVar55 != (byte *)0x6) {
                      pbVar34 = (byte *)(pbVar89 + 7);
                      pbVar89[6] = pbVar89[6] >> 1 & 0x55;
                      if (pbVar55 != (byte *)0x7) {
                        pbVar34 = (byte *)(pbVar89 + 8);
                        pbVar89[7] = pbVar89[7] >> 1 & 0x55;
                        if (pbVar55 != (byte *)0x8) {
                          pbVar34 = (byte *)(pbVar89 + 9);
                          pbVar89[8] = pbVar89[8] >> 1 & 0x55;
                          if (pbVar55 != (byte *)0x9) {
                            pbVar34 = (byte *)(pbVar89 + 10);
                            pbVar89[9] = pbVar89[9] >> 1 & 0x55;
                            if (pbVar55 != (byte *)0xa) {
                              pbVar34 = (byte *)(pbVar89 + 0xb);
                              pbVar89[10] = pbVar89[10] >> 1 & 0x55;
                              if (pbVar55 != (byte *)0xb) {
                                pbVar34 = (byte *)(pbVar89 + 0xc);
                                pbVar89[0xb] = pbVar89[0xb] >> 1 & 0x55;
                                if (pbVar55 != (byte *)0xc) {
                                  pbVar34 = (byte *)(pbVar89 + 0xd);
                                  pbVar89[0xc] = pbVar89[0xc] >> 1 & 0x55;
                                  if (pbVar55 != (byte *)0xd) {
                                    pbVar34 = (byte *)(pbVar89 + 0xe);
                                    pbVar89[0xd] = pbVar89[0xd] >> 1 & 0x55;
                                    if (pbVar55 != (byte *)0xe) {
                                      pbVar34 = (byte *)(pbVar89 + 0xf);
                                      pbVar89[0xe] = pbVar89[0xe] >> 1 & 0x55;
                                      if (pbVar55 == (byte *)0x10) {
                                        pbVar34 = (byte *)(pbVar89 + 0x10);
                                        pbVar89[0xf] = pbVar89[0xf] >> 1 & 0x55;
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
          if (pbVar55 == pbVar68) goto LAB_00964958;
        }
        uVar83 = (((long)pbVar68 - (long)pbVar55) - 0x10U >> 4) + 1;
        lVar70 = uVar83 * 0x10;
        if ((byte *)0xe < pbVar62 + (-(long)pbVar55 - (long)pbVar71)) {
          uVar77 = 0;
          puVar72 = (ulong *)(pbVar89 + (long)pbVar55);
          puVar84 = (ulong *)(pbVar89 + (long)pbVar55);
          do {
            uVar77 = uVar77 + 1;
            LIFT_LANE(auVar91, 0, 8) =
                 CONCAT17(*(byte *)((long)puVar72 + 7) >> 1,
                          CONCAT16(*(byte *)((long)puVar72 + 6) >> 1,
                                   CONCAT15(*(byte *)((long)puVar72 + 5) >> 1,
                                            CONCAT14(*(byte *)((long)puVar72 + 4) >> 1,
                                                     CONCAT13(*(byte *)((long)puVar72 + 3) >> 1,
                                                              CONCAT12(*(byte *)((long)puVar72 + 2)
                                                                       >> 1,CONCAT11(*(byte *)((long
                                                  )puVar72 + 1) >> 1,*(unsigned char *)puVar72 >> 1))))))) &
                 0x5555555555555555;
            LIFT_LANE(auVar91, 8, 1) = (byte)puVar72[1] >> 1 & 0x55;
            LIFT_LANE(auVar91, 9, 1) = *(byte *)((long)puVar72 + 9) >> 1 & 0x55;
            LIFT_LANE(auVar91, 10, 1) = *(byte *)((long)puVar72 + 10) >> 1 & 0x55;
            LIFT_LANE(auVar91, 0xb, 1) = *(byte *)((long)puVar72 + 0xb) >> 1 & 0x55;
            LIFT_LANE(auVar91, 0xc, 1) = *(byte *)((long)puVar72 + 0xc) >> 1 & 0x55;
            LIFT_LANE(auVar91, 0xd, 1) = *(byte *)((long)puVar72 + 0xd) >> 1 & 0x55;
            LIFT_LANE(auVar91, 0xe, 1) = *(byte *)((long)puVar72 + 0xe) >> 1 & 0x55;
            LIFT_LANE(auVar91, 0xf, 1) = *(byte *)((long)puVar72 + 0xf) >> 1 & 0x55;
            puVar84[1] = LIFT_LANE(auVar91, 8, 8);
            *puVar84 = LIFT_LANE(auVar91, 0, 8);
            puVar72 = (ulong *)(puVar72 + 2);
            puVar84 = (ulong *)(puVar84 + 2);
          } while (uVar77 < uVar83);
          pbVar34 = (byte *)(pbVar34 + lVar70);
          if (lVar70 == (long)pbVar68 - (long)pbVar55) goto LAB_00964958;
        }
        *pbVar34 = *pbVar34 >> 1 & 0x55;
        if (((((pbVar62 <= pbVar34 + 1) ||
              (pbVar34[1] = pbVar34[1] >> 1 & 0x55, pbVar62 <= pbVar34 + 2)) ||
             ((pbVar34[2] = pbVar34[2] >> 1 & 0x55, pbVar62 <= pbVar34 + 3 ||
              (((pbVar34[3] = pbVar34[3] >> 1 & 0x55, pbVar62 <= pbVar34 + 4 ||
                (pbVar34[4] = pbVar34[4] >> 1 & 0x55, pbVar62 <= pbVar34 + 5)) ||
               (pbVar34[5] = pbVar34[5] >> 1 & 0x55, pbVar62 <= pbVar34 + 6)))))) ||
            ((pbVar34[6] = pbVar34[6] >> 1 & 0x55, pbVar62 <= pbVar34 + 7 ||
             (pbVar34[7] = pbVar34[7] >> 1 & 0x55, pbVar62 <= pbVar34 + 8)))) ||
           ((pbVar34[8] = pbVar34[8] >> 1 & 0x55, pbVar62 <= pbVar34 + 9 ||
            (((pbVar34[9] = pbVar34[9] >> 1 & 0x55, pbVar62 <= pbVar34 + 10 ||
              (pbVar34[10] = pbVar34[10] >> 1 & 0x55, pbVar62 <= pbVar34 + 0xb)) ||
             ((pbVar34[0xb] = pbVar34[0xb] >> 1 & 0x55, pbVar62 <= pbVar34 + 0xc ||
              ((pbVar34[0xc] = pbVar34[0xc] >> 1 & 0x55, pbVar62 <= pbVar34 + 0xd ||
               (pbVar34[0xd] = pbVar34[0xd] >> 1 & 0x55, pbVar62 <= pbVar34 + 0xe))))))))))
        goto LAB_00964958;
        pbVar34[0xe] = pbVar34[0xe] >> 1 & 0x55;
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
      break;
    case 4:
      pbVar62 = (byte *)(pbVar89 + *(long *)(param_2 + 2));
      iVar87 = 0xf >> (local_10[0] & 0x1f);
      bVar99 = (byte)iVar87 | (byte)(iVar87 << 4);
      if (pbVar89 < pbVar62) {
        pbVar71 = (byte *)(pbVar89 + 1);
        pbVar68 = (byte *)(pbVar62 + (1 - (long)pbVar71));
        pbVar55 = (byte *)(pbVar68);
        if ((byte *)(-(long)pbVar89 & 0xfU) < pbVar68) {
          pbVar55 = (byte *)(-(long)pbVar89 & 0xfU);
        }
        if (pbVar68 < (byte *)0x11) {
          pbVar55 = (byte *)(pbVar68);
        }
        if (pbVar55 == (byte *)0x0) {
          pbVar34 = (byte *)(pbVar89);
        }
        else {
          *pbVar89 = (byte)((int)(uint)*pbVar89 >> (local_10[0] & 0x1f)) & bVar99;
          pbVar34 = (byte *)(pbVar71);
          if (pbVar55 != (byte *)0x1) {
            pbVar34 = (byte *)(pbVar89 + 2);
            pbVar89[1] = (byte)((int)(uint)(ulong)pbVar89[1] >> (local_10[0] & 0x1f)) & bVar99;
            if (pbVar55 != (byte *)0x2) {
              pbVar34 = (byte *)(pbVar89 + 3);
              pbVar89[2] = (byte)((int)(uint)(ulong)pbVar89[2] >> (local_10[0] & 0x1f)) & bVar99;
              if (pbVar55 != (byte *)0x3) {
                pbVar34 = (byte *)(pbVar89 + 4);
                pbVar89[3] = (byte)((int)(uint)(ulong)pbVar89[3] >> (local_10[0] & 0x1f)) & bVar99;
                if (pbVar55 != (byte *)0x4) {
                  pbVar34 = (byte *)(pbVar89 + 5);
                  pbVar89[4] = (byte)((int)(uint)(ulong)pbVar89[4] >> (local_10[0] & 0x1f)) & bVar99;
                  if (pbVar55 != (byte *)0x5) {
                    pbVar34 = (byte *)(pbVar89 + 6);
                    pbVar89[5] = (byte)((int)(uint)(ulong)pbVar89[5] >> (local_10[0] & 0x1f)) & bVar99;
                    if (pbVar55 != (byte *)0x6) {
                      pbVar34 = (byte *)(pbVar89 + 7);
                      pbVar89[6] = (byte)((int)(uint)(ulong)pbVar89[6] >> (local_10[0] & 0x1f)) & bVar99;
                      if (pbVar55 != (byte *)0x7) {
                        pbVar34 = (byte *)(pbVar89 + 8);
                        pbVar89[7] = (byte)((int)(uint)(ulong)pbVar89[7] >> (local_10[0] & 0x1f)) & bVar99;
                        if (pbVar55 != (byte *)0x8) {
                          pbVar34 = (byte *)(pbVar89 + 9);
                          pbVar89[8] = (byte)((int)(uint)(ulong)pbVar89[8] >> (local_10[0] & 0x1f)) &
                                       bVar99;
                          if (pbVar55 != (byte *)0x9) {
                            pbVar34 = (byte *)(pbVar89 + 10);
                            pbVar89[9] = (byte)((int)(uint)(ulong)pbVar89[9] >> (local_10[0] & 0x1f)) &
                                         bVar99;
                            if (pbVar55 != (byte *)0xa) {
                              pbVar34 = (byte *)(pbVar89 + 0xb);
                              pbVar89[10] = (byte)((int)(uint)(ulong)pbVar89[10] >> (local_10[0] & 0x1f)) &
                                            bVar99;
                              if (pbVar55 != (byte *)0xb) {
                                pbVar34 = (byte *)(pbVar89 + 0xc);
                                pbVar89[0xb] = (byte)((int)(uint)(ulong)pbVar89[0xb] >>
                                                     (local_10[0] & 0x1f)) & bVar99;
                                if (pbVar55 != (byte *)0xc) {
                                  pbVar34 = (byte *)(pbVar89 + 0xd);
                                  pbVar89[0xc] = (byte)((int)(uint)(ulong)pbVar89[0xc] >>
                                                       (local_10[0] & 0x1f)) & bVar99;
                                  if (pbVar55 != (byte *)0xd) {
                                    pbVar34 = (byte *)(pbVar89 + 0xe);
                                    pbVar89[0xd] = (byte)((int)(uint)(ulong)pbVar89[0xd] >>
                                                         (local_10[0] & 0x1f)) & bVar99;
                                    if (pbVar55 != (byte *)0xe) {
                                      pbVar34 = (byte *)(pbVar89 + 0xf);
                                      pbVar89[0xe] = (byte)((int)(uint)(ulong)pbVar89[0xe] >>
                                                           (local_10[0] & 0x1f)) & bVar99;
                                      if (pbVar55 == (byte *)0x10) {
                                        pbVar34 = (byte *)(pbVar89 + 0x10);
                                        pbVar89[0xf] = (byte)((int)(uint)(ulong)pbVar89[0xf] >>
                                                             (local_10[0] & 0x1f)) & bVar99;
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
          if (pbVar55 == pbVar68) goto LAB_00964958;
        }
        uVar83 = (((long)pbVar68 - (long)pbVar55) - 0x10U >> 4) + 1;
        lVar70 = uVar83 * 0x10;
        if ((byte *)0xe < pbVar62 + (-(long)pbVar55 - (long)pbVar71)) {
          iVar87 = -local_10[0];
          uVar77 = 0;
          uVar90 = (undefined1)iVar87;
          uVar94 = (undefined1)((uint)iVar87 >> 8);
          uVar95 = (undefined1)((uint)iVar87 >> 0x10);
          uVar96 = (undefined1)((uint)iVar87 >> 0x18);
          pbVar71 = (byte *)(pbVar89 + (long)pbVar55);
          pbVar89 = (byte *)(pbVar89 + (long)pbVar55);
          do {
            uVar77 = uVar77 + 1;
            LIFT_LANE(auVar104, 6, 2) = 0;
            lift_vreg_write_part(auVar104, 0, 6, (uint6)CONCAT14(pbVar71[1],(uint)CONCAT12(pbVar71[1],(ushort)*pbVar71)) &
                 0xffff0000ffff);
            LIFT_LANE(auVar104, 8, 1) = pbVar71[2];
            lift_vreg_write_part(auVar104, 9, 3, 0);
            LIFT_LANE(auVar104, 0xc, 1) = pbVar71[3];
            lift_vreg_write_part(auVar104, 13, 3, 0);
            LIFT_LANE(auVar100, 6, 2) = 0;
            lift_vreg_write_part(auVar100, 0, 6, (uint6)CONCAT14(pbVar71[9],(uint)CONCAT12(pbVar71[9],(ushort)pbVar71[8])) &
                 0xffff0000ffff);
            LIFT_LANE(auVar100, 8, 1) = pbVar71[10];
            lift_vreg_write_part(auVar100, 9, 3, 0);
            LIFT_LANE(auVar100, 0xc, 1) = pbVar71[0xb];
            lift_vreg_write_part(auVar100, 13, 3, 0);
            lift_vreg_write_part(auVar97, 1, 3, 0);
            LIFT_LANE(auVar97, 0, 1) = pbVar71[4];
            LIFT_LANE(auVar97, 4, 1) = pbVar71[5];
            lift_vreg_write_part(auVar97, 5, 3, 0);
            LIFT_LANE(auVar97, 8, 1) = pbVar71[6];
            lift_vreg_write_part(auVar97, 9, 3, 0);
            LIFT_LANE(auVar97, 0xc, 1) = pbVar71[7];
            lift_vreg_write_part(auVar97, 13, 3, 0);
            lift_vreg_write_part(auVar92, 1, 3, 0);
            LIFT_LANE(auVar92, 0, 1) = pbVar71[0xc];
            LIFT_LANE(auVar92, 4, 1) = pbVar71[0xd];
            lift_vreg_write_part(auVar92, 5, 3, 0);
            LIFT_LANE(auVar92, 8, 1) = pbVar71[0xe];
            lift_vreg_write_part(auVar92, 9, 3, 0);
            LIFT_LANE(auVar92, 0xc, 1) = pbVar71[0xf];
            lift_vreg_write_part(auVar92, 13, 3, 0);
            LIFT_LANE(auVar101, 4, 1) = uVar90;
            LIFT_LANE(auVar101, 0, 4) = iVar87;
            LIFT_LANE(auVar101, 5, 1) = uVar94;
            LIFT_LANE(auVar101, 6, 1) = uVar95;
            LIFT_LANE(auVar101, 7, 1) = uVar96;
            LIFT_LANE(auVar101, 8, 1) = uVar90;
            LIFT_LANE(auVar101, 9, 1) = uVar94;
            LIFT_LANE(auVar101, 10, 1) = uVar95;
            LIFT_LANE(auVar101, 0xb, 1) = uVar96;
            LIFT_LANE(auVar101, 0xc, 1) = uVar90;
            LIFT_LANE(auVar101, 0xd, 1) = uVar94;
            LIFT_LANE(auVar101, 0xe, 1) = uVar95;
            LIFT_LANE(auVar101, 0xf, 1) = uVar96;
            auVar105 = NEON_sshl(auVar104,auVar101,4);
            LIFT_LANE(auVar10, 4, 1) = uVar90;
            LIFT_LANE(auVar10, 0, 4) = iVar87;
            LIFT_LANE(auVar10, 5, 1) = uVar94;
            LIFT_LANE(auVar10, 6, 1) = uVar95;
            LIFT_LANE(auVar10, 7, 1) = uVar96;
            LIFT_LANE(auVar10, 8, 1) = uVar90;
            LIFT_LANE(auVar10, 9, 1) = uVar94;
            LIFT_LANE(auVar10, 10, 1) = uVar95;
            LIFT_LANE(auVar10, 0xb, 1) = uVar96;
            LIFT_LANE(auVar10, 0xc, 1) = uVar90;
            LIFT_LANE(auVar10, 0xd, 1) = uVar94;
            LIFT_LANE(auVar10, 0xe, 1) = uVar95;
            LIFT_LANE(auVar10, 0xf, 1) = uVar96;
            auVar101 = NEON_sshl(auVar100,auVar10,4);
            LIFT_LANE(auVar11, 4, 1) = uVar90;
            LIFT_LANE(auVar11, 0, 4) = iVar87;
            LIFT_LANE(auVar11, 5, 1) = uVar94;
            LIFT_LANE(auVar11, 6, 1) = uVar95;
            LIFT_LANE(auVar11, 7, 1) = uVar96;
            LIFT_LANE(auVar11, 8, 1) = uVar90;
            LIFT_LANE(auVar11, 9, 1) = uVar94;
            LIFT_LANE(auVar11, 10, 1) = uVar95;
            LIFT_LANE(auVar11, 0xb, 1) = uVar96;
            LIFT_LANE(auVar11, 0xc, 1) = uVar90;
            LIFT_LANE(auVar11, 0xd, 1) = uVar94;
            LIFT_LANE(auVar11, 0xe, 1) = uVar95;
            LIFT_LANE(auVar11, 0xf, 1) = uVar96;
            auVar98 = NEON_sshl(auVar97,auVar11,4);
            LIFT_LANE(auVar12, 4, 1) = uVar90;
            LIFT_LANE(auVar12, 0, 4) = iVar87;
            LIFT_LANE(auVar12, 5, 1) = uVar94;
            LIFT_LANE(auVar12, 6, 1) = uVar95;
            LIFT_LANE(auVar12, 7, 1) = uVar96;
            LIFT_LANE(auVar12, 8, 1) = uVar90;
            LIFT_LANE(auVar12, 9, 1) = uVar94;
            LIFT_LANE(auVar12, 10, 1) = uVar95;
            LIFT_LANE(auVar12, 0xb, 1) = uVar96;
            LIFT_LANE(auVar12, 0xc, 1) = uVar90;
            LIFT_LANE(auVar12, 0xd, 1) = uVar94;
            LIFT_LANE(auVar12, 0xe, 1) = uVar95;
            LIFT_LANE(auVar12, 0xf, 1) = uVar96;
            auVar93 = NEON_sshl(auVar92,auVar12,4);
            LIFT_LANE(auVar105, 0, 8) =
                 CONCAT17(LIFT_LANE(auVar98, 0xc, 1) & bVar99,
                          CONCAT16(LIFT_LANE(auVar98, 8, 1) & bVar99,
                                   CONCAT15(LIFT_LANE(auVar98, 4, 1) & bVar99,
                                            CONCAT14(LIFT_LANE(auVar98, 0, 1) & bVar99,
                                                     CONCAT13(LIFT_LANE(auVar105, 0xc, 1) & bVar99,
                                                              CONCAT12(LIFT_LANE(auVar105, 8, 1) & bVar99,
                                                                       CONCAT11(LIFT_LANE(auVar105, 4, 1) & bVar99
                                                                                ,LIFT_LANE(auVar105, 0, 1) &
                                                                                 bVar99)))))));
            LIFT_LANE(auVar105, 8, 1) = LIFT_LANE(auVar101, 0, 1) & bVar99;
            LIFT_LANE(auVar105, 9, 1) = LIFT_LANE(auVar101, 4, 1) & bVar99;
            LIFT_LANE(auVar105, 10, 1) = LIFT_LANE(auVar101, 8, 1) & bVar99;
            LIFT_LANE(auVar105, 0xb, 1) = LIFT_LANE(auVar101, 0xc, 1) & bVar99;
            LIFT_LANE(auVar105, 0xc, 1) = LIFT_LANE(auVar93, 0, 1) & bVar99;
            LIFT_LANE(auVar105, 0xd, 1) = LIFT_LANE(auVar93, 4, 1) & bVar99;
            LIFT_LANE(auVar105, 0xe, 1) = LIFT_LANE(auVar93, 8, 1) & bVar99;
            LIFT_LANE(auVar105, 0xf, 1) = LIFT_LANE(auVar93, 0xc, 1) & bVar99;
            *(long *)(pbVar89 + 8) = LIFT_LANE(auVar105, 8, 8);
            *(undefined8 *)pbVar89 = LIFT_LANE(auVar105, 0, 8);
            pbVar71 = (byte *)(pbVar71 + 0x10);
            pbVar89 = (byte *)(pbVar89 + 0x10);
          } while (uVar77 < uVar83);
          pbVar34 = (byte *)(pbVar34 + lVar70);
          if (lVar70 == (long)pbVar68 - (long)pbVar55) goto LAB_00964958;
        }
        *pbVar34 = (byte)((int)(uint)*pbVar34 >> (local_10[0] & 0x1f)) & bVar99;
        if (((((pbVar62 <= pbVar34 + 1) ||
              (pbVar34[1] = (byte)((int)(uint)pbVar34[1] >> (local_10[0] & 0x1f)) & bVar99,
              pbVar62 <= pbVar34 + 2)) ||
             (pbVar34[2] = (byte)((int)(uint)pbVar34[2] >> (local_10[0] & 0x1f)) & bVar99,
             pbVar62 <= pbVar34 + 3)) ||
            ((pbVar34[3] = (byte)((int)(uint)pbVar34[3] >> (local_10[0] & 0x1f)) & bVar99,
             pbVar62 <= pbVar34 + 4 ||
             (pbVar34[4] = (byte)((int)(uint)pbVar34[4] >> (local_10[0] & 0x1f)) & bVar99,
             pbVar62 <= pbVar34 + 5)))) ||
           ((((pbVar34[5] = (byte)((int)(uint)pbVar34[5] >> (local_10[0] & 0x1f)) & bVar99,
              pbVar62 <= pbVar34 + 6 ||
              ((pbVar34[6] = (byte)((int)(uint)pbVar34[6] >> (local_10[0] & 0x1f)) & bVar99,
               pbVar62 <= pbVar34 + 7 ||
               (pbVar34[7] = (byte)((int)(uint)pbVar34[7] >> (local_10[0] & 0x1f)) & bVar99,
               pbVar62 <= pbVar34 + 8)))) ||
             (pbVar34[8] = (byte)((int)(uint)pbVar34[8] >> (local_10[0] & 0x1f)) & bVar99,
             pbVar62 <= pbVar34 + 9)) ||
            ((((pbVar34[9] = (byte)((int)(uint)pbVar34[9] >> (local_10[0] & 0x1f)) & bVar99,
               pbVar62 <= pbVar34 + 10 ||
               (pbVar34[10] = (byte)((int)(uint)pbVar34[10] >> (local_10[0] & 0x1f)) & bVar99,
               pbVar62 <= pbVar34 + 0xb)) ||
              (pbVar34[0xb] = (byte)((int)(uint)pbVar34[0xb] >> (local_10[0] & 0x1f)) & bVar99,
              pbVar62 <= pbVar34 + 0xc)) ||
             ((pbVar34[0xc] = (byte)((int)(uint)pbVar34[0xc] >> (local_10[0] & 0x1f)) & bVar99,
              pbVar62 <= pbVar34 + 0xd ||
              (pbVar34[0xd] = (byte)((int)(uint)pbVar34[0xd] >> (local_10[0] & 0x1f)) & bVar99,
              pbVar62 <= pbVar34 + 0xe)))))))) goto LAB_00964958;
        pbVar34[0xe] = (byte)((int)(uint)pbVar34[0xe] >> (local_10[0] & 0x1f)) & bVar99;
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
      break;
    case 8:
      lVar70 = *(long *)(param_2 + 2);
      if (pbVar89 < pbVar89 + lVar70) {
        iVar87 = 0;
        pbVar62 = (byte *)(pbVar89);
        do {
          lVar76 = (long)iVar87;
          iVar87 = iVar87 + 1;
          pbVar71 = (byte *)(pbVar62 + 1);
          *pbVar62 = (byte)((int)(uint)*pbVar62 >> (local_10[lVar76] & 0x1f));
          if ((int)uVar58 <= iVar87) {
            iVar87 = 0;
          }
          pbVar62 = (byte *)(pbVar71);
        } while (pbVar71 != pbVar89 + lVar70);
LAB_00964958:
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
      break;
    case 0x10:
      lVar70 = *(long *)(param_2 + 2);
      if (pbVar89 < pbVar89 + lVar70) {
        iVar87 = 0;
        pbVar62 = (byte *)(pbVar89);
        do {
          lVar76 = (long)iVar87;
          iVar87 = iVar87 + 1;
          iVar88 = (int)(uint)CONCAT11(*pbVar62,pbVar62[1]) >> (local_10[lVar76] & 0x1f);
          if ((int)uVar58 <= iVar87) {
            iVar87 = 0;
          }
          pbVar71 = (byte *)(pbVar62 + 2);
          *pbVar62 = (byte)((uint)iVar88 >> 8);
          pbVar62[1] = (byte)iVar88;
          pbVar62 = (byte *)(pbVar71);
        } while (pbVar71 < pbVar89 + lVar70);
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
    }
switchD_00963f78_caseD_3:
    if ((uVar57 >> 2 & 1) != 0) {
      pbVar89 = (byte *)(*(long *)(param_1 + 0x260) + 1);
LAB_00964180:
      bVar99 = *(byte *)((long)param_2 + 0x11);
      if (bVar99 < 8) {
        uVar57 = *param_2;
        if (bVar99 == 2) {
          if (uVar57 != 0) {
            pbVar62 = (byte *)(pbVar89 + ((ulong)uVar57 - 1));
            pbVar71 = (byte *)(pbVar89 + (uVar57 - 1 >> 2));
            uVar85 = (~(uVar57 + 3) & 3) << 1;
            do {
              uVar75 = uVar85 + 2;
              pbVar55 = (byte *)(pbVar71 + -1);
              if (uVar85 != 6) {
                pbVar55 = (byte *)(pbVar71);
              }
              pbVar68 = (byte *)(pbVar62 + -1);
              *pbVar62 = (byte)((int)(uint)*pbVar71 >> (uVar85 & 0x1f)) & 3;
              if (uVar85 == 6) {
                uVar75 = 0;
              }
              pbVar62 = (byte *)(pbVar68);
              pbVar71 = (byte *)(pbVar55);
              uVar85 = uVar75;
            } while (pbVar68 != pbVar89 + ((ulong)uVar57 - 1) + ~(ulong)(uVar57 - 1));
          }
        }
        else if (bVar99 == 4) {
          iVar87 = 4;
          if ((uVar57 + 1 & 1) != 0) {
            iVar87 = 0;
          }
          if (uVar57 != 0) {
            pbVar62 = (byte *)(pbVar89 + ((ulong)uVar57 - 1));
            pbVar71 = (byte *)(pbVar89 + (uVar57 - 1 >> 1));
            do {
              pbVar55 = (byte *)(pbVar71 + -1);
              if (iVar87 != 4) {
                pbVar55 = (byte *)(pbVar71);
              }
              pbVar68 = (byte *)(pbVar62 + -1);
              *pbVar62 = (byte)((int)(uint)*pbVar71 >> iVar87) & 0xf;
              bVar14 = iVar87 != 4;
              iVar87 = 0;
              if (bVar14) {
                iVar87 = 4;
              }
              pbVar62 = (byte *)(pbVar68);
              pbVar71 = (byte *)(pbVar55);
            } while (pbVar68 != pbVar89 + ((ulong)uVar57 - 1) + ~(ulong)(uVar57 - 1));
          }
        }
        else if (bVar99 == 1) {
          if (uVar57 != 0) {
            pbVar62 = (byte *)(pbVar89 + ((ulong)uVar57 - 1));
            pbVar71 = (byte *)(pbVar89 + (uVar57 - 1 >> 3));
            uVar85 = ~(uVar57 + 7) & 7;
            do {
              pbVar55 = (byte *)(pbVar71 + -1);
              if (uVar85 != 7) {
                pbVar55 = (byte *)(pbVar71);
              }
              pbVar68 = (byte *)(pbVar62 + -1);
              *pbVar62 = (byte)((int)(uint)*pbVar71 >> (uVar85 & 0x1f)) & 1;
              uVar75 = 0;
              if (uVar85 != 7) {
                uVar75 = uVar85 + 1;
              }
              pbVar62 = (byte *)(pbVar68);
              pbVar71 = (byte *)(pbVar55);
              uVar85 = uVar75;
            } while (pbVar68 != pbVar89 + ((ulong)uVar57 - 1) + ~(ulong)(uVar57 - 1));
          }
        }
        *(undefined1 *)((long)param_2 + 0x11) = 8;
        *(byte *)((long)param_2 + 0x13) = *(byte *)((long)param_2 + 0x12) << 3;
        *(ulong *)(param_2 + 2) = (ulong)(*(byte *)((long)param_2 + 0x12) * uVar57);
      }
    }
    if ((char)param_2[4] == '\x03') goto LAB_00964160;
  }
  uVar57 = *(uint *)(param_1 + 0x16c);
  if ((uVar57 & 1) != 0) {
    png_do_bgr(param_2,*(long *)(param_1 + 0x260) + 1);
    uVar57 = *(uint *)(param_1 + 0x16c);
  }
  if ((uVar57 >> 0x10 & 1) != 0) {
    png_do_packswap(param_2,*(long *)(param_1 + 0x260) + 1);
    uVar57 = *(uint *)(param_1 + 0x16c);
  }
  if ((uVar57 >> 0xf & 1) != 0) {
    uVar94 = (undefined1)((ushort)*(undefined2 *)(param_1 + 0x2b8) >> 8);
    uVar85 = *(uint *)(param_1 + 0x168);
    uVar90 = (undefined1)*(undefined2 *)(param_1 + 0x2b8);
    lVar70 = *(long *)(param_1 + 0x260) + 1;
    uVar75 = *param_2;
    uVar83 = (ulong)uVar75;
    if ((char)param_2[4] == '\0') {
      if (*(char *)((long)param_2 + 0x11) == '\b') {
        if ((uVar85 >> 7 & 1) == 0) {
          puVar78 = (undefined1 *)(lVar70 + uVar83);
          puVar63 = (undefined1 *)(lVar70 + uVar83 * 2);
          if (uVar75 != 0) {
            puVar61 = (undefined1 *)(puVar78 + ~(ulong)(uVar75 - 1));
            do {
              puVar78 = (undefined1 *)(puVar78 + -1);
              puVar63[-1] = *puVar78;
              puVar63 = (undefined1 *)(puVar63 + -2);
              *puVar63 = uVar90;
            } while (puVar78 != puVar61);
          }
          *(undefined1 *)((long)param_2 + 0x12) = 2;
          *(undefined1 *)((long)param_2 + 0x13) = 0x10;
          *(ulong *)(param_2 + 2) = (uVar83 & 0x7fffffff) << 1;
          uVar57 = *(uint *)(param_1 + 0x16c);
        }
        else {
          puVar78 = (undefined1 *)(lVar70 + uVar83);
          puVar63 = (undefined1 *)(lVar70 + uVar83 * 2);
          if (1 < uVar75) {
            puVar61 = (undefined1 *)(puVar63);
            do {
              puVar61[-1] = uVar90;
              puVar78 = (undefined1 *)(puVar78 + -1);
              puVar61 = (undefined1 *)(puVar61 + -2);
              *puVar61 = *puVar78;
            } while (puVar61 != puVar63 + (ulong)(uVar75 - 2) * -2 + -2);
            puVar63 = (undefined1 *)(puVar63 + ~(ulong)(uVar75 - 2) * 2);
          }
          puVar63[-1] = uVar90;
          *(undefined1 *)((long)param_2 + 0x12) = 2;
          *(undefined1 *)((long)param_2 + 0x13) = 0x10;
          *(ulong *)(param_2 + 2) = (uVar83 & 0x7fffffff) << 1;
          uVar57 = *(uint *)(param_1 + 0x16c);
        }
      }
      else {
        if (*(char *)((long)param_2 + 0x11) != '\x10') goto joined_r0x0096366c;
        if ((uVar85 >> 7 & 1) == 0) {
          puVar78 = (undefined1 *)(lVar70 + uVar83 * 2);
          puVar63 = (undefined1 *)(lVar70 + uVar83 * 4);
          if (uVar75 != 0) {
            puVar61 = (undefined1 *)(puVar78 + (ulong)(uVar75 - 1) * -2 + -2);
            do {
              puVar63[-1] = puVar78[-1];
              puVar78 = (undefined1 *)(puVar78 + -2);
              puVar63[-2] = *puVar78;
              puVar63[-3] = uVar94;
              puVar63 = (undefined1 *)(puVar63 + -4);
              *puVar63 = uVar90;
            } while (puVar78 != puVar61);
          }
          uVar90 = 2;
        }
        else {
          puVar78 = (undefined1 *)(lVar70 + (ulong)uVar75 * 2);
          puVar63 = (undefined1 *)(lVar70 + (ulong)uVar75 * 4);
          if (1 < uVar75) {
            puVar61 = (undefined1 *)(puVar63);
            do {
              puVar61[-1] = uVar94;
              puVar61[-2] = uVar90;
              puVar61[-3] = puVar78[-1];
              puVar78 = (undefined1 *)(puVar78 + -2);
              puVar61 = (undefined1 *)(puVar61 + -4);
              *puVar61 = *puVar78;
            } while (puVar61 != puVar63 + (ulong)(uVar75 - 2) * -4 + -4);
            puVar63 = (undefined1 *)(puVar63 + ~(ulong)(uVar75 - 2) * 4);
          }
          puVar63[-1] = uVar94;
          puVar63[-2] = uVar90;
          uVar90 = 2;
        }
LAB_00964104:
        *(undefined1 *)((long)param_2 + 0x12) = uVar90;
        *(undefined1 *)((long)param_2 + 0x13) = 0x20;
        *(ulong *)(param_2 + 2) = (uVar83 & 0x3fffffff) << 2;
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
    }
    else if ((char)param_2[4] == '\x02') {
      if (*(char *)((long)param_2 + 0x11) == '\b') {
        if ((uVar85 >> 7 & 1) == 0) {
          puVar78 = (undefined1 *)(lVar70 + uVar83 * 3);
          puVar63 = (undefined1 *)(puVar78 + uVar83);
          if (uVar75 != 0) {
            puVar61 = (undefined1 *)(puVar78 + (ulong)(uVar75 - 1) * -3 + -3);
            do {
              puVar63[-1] = puVar78[-1];
              puVar63[-2] = puVar78[-2];
              puVar78 = (undefined1 *)(puVar78 + -3);
              puVar63[-3] = *puVar78;
              puVar63 = (undefined1 *)(puVar63 + -4);
              *puVar63 = uVar90;
            } while (puVar78 != puVar61);
          }
          uVar90 = 4;
          goto LAB_00964104;
        }
        puVar78 = (undefined1 *)(lVar70 + uVar83 * 3);
        puVar63 = (undefined1 *)(puVar78 + uVar83);
        if (1 < uVar75) {
          puVar61 = (undefined1 *)(puVar63);
          do {
            puVar61[-1] = uVar90;
            puVar61[-2] = puVar78[-1];
            puVar61[-3] = puVar78[-2];
            puVar78 = (undefined1 *)(puVar78 + -3);
            puVar61 = (undefined1 *)(puVar61 + -4);
            *puVar61 = *puVar78;
          } while (puVar61 != puVar63 + (ulong)(uVar75 - 2) * -4 + -4);
          puVar63 = (undefined1 *)(puVar63 + ~(ulong)(uVar75 - 2) * 4);
        }
        puVar63[-1] = uVar90;
        *(undefined1 *)((long)param_2 + 0x12) = 4;
        *(undefined1 *)((long)param_2 + 0x13) = 0x20;
        *(ulong *)(param_2 + 2) = (uVar83 & 0x3fffffff) << 2;
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
      else {
        if (*(char *)((long)param_2 + 0x11) != '\x10') goto joined_r0x0096366c;
        if ((uVar85 >> 7 & 1) == 0) {
          puVar78 = (undefined1 *)(lVar70 + uVar83 * 8);
          puVar63 = (undefined1 *)(puVar78 + uVar83 * -2);
          if (uVar75 != 0) {
            puVar61 = (undefined1 *)(puVar63 + (ulong)(uVar75 - 1) * -6 + -6);
            do {
              puVar78[-1] = puVar63[-1];
              puVar78[-2] = puVar63[-2];
              puVar78[-3] = puVar63[-3];
              puVar78[-4] = puVar63[-4];
              puVar78[-5] = puVar63[-5];
              puVar63 = (undefined1 *)(puVar63 + -6);
              puVar78[-6] = *puVar63;
              puVar78[-7] = uVar94;
              puVar78 = (undefined1 *)(puVar78 + -8);
              *puVar78 = uVar90;
            } while (puVar63 != puVar61);
          }
        }
        else {
          puVar78 = (undefined1 *)(lVar70 + uVar83 * 8);
          puVar63 = (undefined1 *)(puVar78 + uVar83 * -2);
          if (1 < uVar75) {
            puVar61 = (undefined1 *)(puVar78);
            do {
              puVar61[-1] = uVar94;
              puVar61[-2] = uVar90;
              puVar61[-3] = puVar63[-1];
              puVar61[-4] = puVar63[-2];
              puVar61[-5] = puVar63[-3];
              puVar61[-6] = puVar63[-4];
              puVar61[-7] = puVar63[-5];
              puVar63 = (undefined1 *)(puVar63 + -6);
              puVar61 = (undefined1 *)(puVar61 + -8);
              *puVar61 = *puVar63;
            } while (puVar61 != puVar78 + (ulong)(uVar75 - 2) * -8 + -8);
            puVar78 = (undefined1 *)(puVar78 + ~(ulong)(uVar75 - 2) * 8);
          }
          puVar78[-1] = uVar94;
          puVar78[-2] = uVar90;
        }
        *(undefined1 *)((long)param_2 + 0x12) = 4;
        *(undefined1 *)((long)param_2 + 0x13) = 0x40;
        *(ulong *)(param_2 + 2) = (uVar83 & 0x1fffffff) << 3;
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
    }
  }
  if ((uVar57 >> 0x11 & 1) != 0) {
    uVar85 = *param_2;
    lVar70 = *(long *)(param_1 + 0x260) + 1;
    if ((char)param_2[4] == '\x06') {
      puVar78 = (undefined1 *)(lVar70 + *(long *)(param_2 + 2));
      if (*(char *)((long)param_2 + 0x11) == '\b') {
        if (uVar85 != 0) {
          puVar63 = (undefined1 *)(puVar78);
          do {
            uVar90 = puVar63[-2];
            uVar94 = puVar63[-1];
            puVar63[-2] = puVar63[-3];
            puVar63[-1] = uVar90;
            puVar61 = (undefined1 *)(puVar63 + -4);
            puVar63[-3] = *puVar61;
            *puVar61 = uVar94;
            puVar63 = (undefined1 *)(puVar61);
          } while (puVar61 != puVar78 + (ulong)(uVar85 - 1) * -4 + -4);
          uVar57 = *(uint *)(param_1 + 0x16c);
        }
      }
      else if (uVar85 != 0) {
        puVar63 = (undefined1 *)(puVar78);
        do {
          uVar90 = puVar63[-1];
          uVar94 = puVar63[-2];
          puVar63[-1] = puVar63[-3];
          puVar63[-2] = puVar63[-4];
          puVar63[-3] = puVar63[-5];
          puVar63[-4] = puVar63[-6];
          puVar63[-5] = puVar63[-7];
          puVar61 = (undefined1 *)(puVar63 + -8);
          puVar63[-6] = *puVar61;
          puVar63[-7] = uVar90;
          *puVar61 = uVar94;
          puVar63 = (undefined1 *)(puVar61);
        } while (puVar61 != puVar78 + (ulong)(uVar85 - 1) * -8 + -8);
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
    }
    else if ((char)param_2[4] == '\x04') {
      puVar78 = (undefined1 *)(lVar70 + *(long *)(param_2 + 2));
      if (*(char *)((long)param_2 + 0x11) == '\b') {
        if (uVar85 != 0) {
          puVar63 = (undefined1 *)(puVar78);
          do {
            uVar90 = puVar63[-1];
            puVar61 = (undefined1 *)(puVar63 + -2);
            puVar63[-1] = *puVar61;
            *puVar61 = uVar90;
            puVar63 = (undefined1 *)(puVar61);
          } while (puVar61 != puVar78 + (ulong)(uVar85 - 1) * -2 + -2);
          uVar57 = *(uint *)(param_1 + 0x16c);
        }
      }
      else if (uVar85 != 0) {
        puVar63 = (undefined1 *)(puVar78);
        do {
          uVar90 = puVar63[-1];
          puVar63[-1] = puVar63[-3];
          uVar94 = puVar63[-2];
          puVar61 = (undefined1 *)(puVar63 + -4);
          puVar63[-2] = *puVar61;
          puVar63[-3] = uVar90;
          *puVar61 = uVar94;
          puVar63 = (undefined1 *)(puVar61);
        } while (puVar61 != puVar78 + (ulong)(uVar85 - 1) * -4 + -4);
        uVar57 = *(uint *)(param_1 + 0x16c);
      }
    }
  }
joined_r0x0096366c:
  if ((uVar57 >> 4 & 1) != 0) {
    png_do_swap(param_2,*(long *)(param_1 + 0x260) + 1);
    uVar57 = *(uint *)(param_1 + 0x16c);
  }
  if ((uVar57 >> 0x14 & 1) == 0) {
    return;
  }
  if (*(void **)(param_1 + 0x148) != (void *)0x0) {
    lift_icall((void *)(param_1 + 0x148), param_1,param_2,*(long *)(param_1 + 0x260) + 1);
  }
  cVar74 = *(char *)(param_1 + 0x160);
  if (cVar74 == '\0') {
    cVar3 = *(char *)(param_1 + 0x161);
    cVar74 = *(char *)((long)param_2 + 0x11);
  }
  else {
    *(char *)((long)param_2 + 0x11) = cVar74;
    cVar3 = *(char *)(param_1 + 0x161);
  }
  if (cVar3 == '\0') {
    bVar99 = *(char *)((long)param_2 + 0x12) * cVar74;
    uVar57 = *param_2;
    *(byte *)((long)param_2 + 0x13) = bVar99;
  }
  else {
    *(char *)((long)param_2 + 0x12) = cVar3;
    bVar99 = cVar3 * cVar74;
    uVar57 = *param_2;
    *(byte *)((long)param_2 + 0x13) = bVar99;
  }
  if (bVar99 < 8) {
    *(ulong *)(param_2 + 2) = (ulong)uVar57 * (ulong)bVar99 + 7 >> 3;
  }
  else {
    *(ulong *)(param_2 + 2) = (ulong)uVar57 * (ulong)(bVar99 >> 3);
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_read_transformations_863518(0x863518UL, (void *)static_cast<void (*)(long, uint *)>(&lift_c_png_do_read_transformations));
