#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00960480 @ 0x960480

void lift_c_FUN_00960480(uint param_1,undefined1 param_2,char *param_3,byte *param_4,long param_5) LIFT_C_LABEL("FUN_00960480");
void lift_c_FUN_00960480(uint param_1,undefined1 param_2,char *param_3,byte *param_4,long param_5)

{
  byte *pbVar1;
  ushort uVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  byte bVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  long lVar15;
  long lVar16;
  
  lVar12 = *(long *)(param_5 + 0x2f0);
  lVar16 = *(long *)(param_5 + 0x300);
  uVar10 = *(uint *)(param_5 + 0x168) >> 0xd & 1;
  lVar15 = *(long *)(param_5 + 0x308);
  lVar11 = *(long *)(param_5 + 0x2f8);
  lVar14 = *(long *)(param_5 + 0x310);
  lVar13 = *(long *)(param_5 + 0x318);
  uVar6 = *(uint *)(param_5 + 0x2e8);
  switch(param_2) {
  case 0:
    switch(*param_3) {
    case '\x01':
      uVar10 = 7;
      uVar6 = 0;
      if (param_1 != 0) {
        do {
          if (((int)(uint)*param_4 >> (uVar10 & 0x1f) & 1U) == (uint)*(ushort *)(param_5 + 0x340)) {
            *param_4 = (byte)(0x7f7f >> (7 - uVar10 & 0x1f)) & *param_4 |
                       (char)*(undefined2 *)(param_5 + 0x2c8) << (ulong)(uVar10 & 0x1f);
            if (uVar10 != 0) goto LAB_00960da4;
LAB_00960d6c:
            param_4 = param_4 + 1;
            uVar10 = 7;
          }
          else {
            if (uVar10 == 0) goto LAB_00960d6c;
LAB_00960da4:
            uVar10 = uVar10 - 1;
          }
          uVar6 = uVar6 + 1;
          if (uVar6 == param_1) {
            return;
          }
        } while( true );
      }
      break;
    case '\x02':
      if (lVar12 == 0) {
        uVar10 = 6;
        uVar6 = 0;
        if (param_1 != 0) {
          do {
            if (((int)(uint)*param_4 >> (uVar10 & 0x1f) & 3U) == (uint)*(ushort *)(param_5 + 0x340))
            {
              *param_4 = (byte)(0x3f3f >> (6 - uVar10 & 0x1f)) & *param_4 |
                         (char)*(undefined2 *)(param_5 + 0x2c8) << (ulong)(uVar10 & 0x1f);
            }
            if (uVar10 == 0) {
              param_4 = param_4 + 1;
              uVar10 = 6;
            }
            else {
              uVar10 = uVar10 - 2;
            }
            uVar6 = uVar6 + 1;
          } while (uVar6 != param_1);
          return;
        }
      }
      else if (param_1 != 0) {
        uVar10 = 6;
        uVar6 = 0;
        do {
          bVar7 = *param_4;
          uVar8 = (int)(uint)(ulong)bVar7 >> (uVar10 & 0x1f) & 3;
          if (uVar8 == *(ushort *)(param_5 + 0x340)) {
            bVar7 = (byte)(0x3f3f >> (6 - uVar10 & 0x1f)) & bVar7 |
                    (char)*(undefined2 *)(param_5 + 0x2c8) << (ulong)(uVar10 & 0x1f);
          }
          else {
            bVar7 = (*(byte *)(lVar12 + (ulong)(uVar8 << 4 | uVar8 << 2 | uVar8 | uVar8 << 6)) >> 6)
                    << (ulong)(uVar10 & 0x1f) | (byte)(0x3f3f >> (6 - uVar10 & 0x1f)) & bVar7;
          }
          *param_4 = bVar7;
          if (uVar10 == 0) {
            param_4 = param_4 + 1;
            uVar10 = 6;
          }
          else {
            uVar10 = uVar10 - 2;
          }
          uVar6 = uVar6 + 1;
        } while (uVar6 != param_1);
      }
      break;
    case '\x04':
      if (lVar12 == 0) {
        uVar10 = 4;
        uVar6 = 0;
        if (param_1 != 0) {
          do {
            if (((int)(uint)*param_4 >> (uVar10 & 0x1f) & 0xfU) ==
                (uint)*(ushort *)(param_5 + 0x340)) {
              *param_4 = (byte)(0xf0f >> (4 - uVar10 & 0x1f)) & *param_4 |
                         (char)*(undefined2 *)(param_5 + 0x2c8) << (ulong)(uVar10 & 0x1f);
            }
            if (uVar10 == 0) {
              param_4 = param_4 + 1;
              uVar10 = 4;
            }
            else {
              uVar10 = uVar10 - 4;
            }
            uVar6 = uVar6 + 1;
          } while (uVar6 != param_1);
          return;
        }
      }
      else if (param_1 != 0) {
        uVar10 = 4;
        uVar6 = 0;
        do {
          bVar7 = *param_4;
          uVar8 = (int)(uint)(ulong)bVar7 >> (uVar10 & 0x1f) & 0xf;
          if (uVar8 == *(ushort *)(param_5 + 0x340)) {
            bVar7 = (byte)(0xf0f >> (4 - uVar10 & 0x1f)) & bVar7 |
                    (char)*(undefined2 *)(param_5 + 0x2c8) << (ulong)(uVar10 & 0x1f);
          }
          else {
            bVar7 = (*(byte *)(lVar12 + (ulong)(uVar8 | uVar8 << 4)) >> 4) << (ulong)(uVar10 & 0x1f)
                    | (byte)(0xf0f >> (4 - uVar10 & 0x1f)) & bVar7;
          }
          *param_4 = bVar7;
          if (uVar10 == 0) {
            param_4 = param_4 + 1;
            uVar10 = 4;
          }
          else {
            uVar10 = uVar10 - 4;
          }
          uVar6 = uVar6 + 1;
        } while (uVar6 != param_1);
      }
      break;
    case '\b':
      if (lVar12 == 0) {
        lVar11 = 0;
        if (param_1 != 0) {
          do {
            if ((ushort)param_4[lVar11] == *(ushort *)(param_5 + 0x340)) {
              param_4[lVar11] = (byte)*(undefined2 *)(param_5 + 0x2c8);
            }
            lVar11 = lVar11 + 1;
          } while ((uint)lVar11 < param_1);
        }
      }
      else if (param_1 != 0) {
        lVar11 = 0;
        do {
          if (*(ushort *)(param_5 + 0x340) == (ushort)param_4[lVar11]) {
            bVar7 = *(byte *)(param_5 + 0x2c8);
          }
          else {
            bVar7 = *(byte *)(lVar12 + (ulong)param_4[lVar11]);
          }
          param_4[lVar11] = bVar7;
          lVar11 = lVar11 + 1;
        } while ((uint)lVar11 < param_1);
      }
      break;
    case '\x10':
      if (lVar11 == 0) {
        if (param_1 != 0) {
          pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 2);
          do {
            if (*(short *)(param_5 + 0x340) == CONCAT11(*param_4,param_4[1])) {
              *param_4 = *(byte *)(param_5 + 0x2c9);
              param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c8);
            }
            param_4 = param_4 + 2;
          } while (param_4 != pbVar1);
        }
      }
      else if (param_1 != 0) {
        pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 2);
        do {
          if (*(short *)(param_5 + 0x340) == CONCAT11(*param_4,param_4[1])) {
            *param_4 = *(byte *)(param_5 + 0x2c9);
            param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c8);
          }
          else {
            uVar3 = *(undefined2 *)
                     (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[1] >> (uVar6 & 0x1f)) * 8) +
                     (ulong)*param_4 * 2);
            param_4[1] = (byte)uVar3;
            *param_4 = (byte)((ushort)uVar3 >> 8);
          }
          param_4 = param_4 + 2;
        } while (param_4 != pbVar1);
      }
    }
    break;
  case 2:
    if (*param_3 == '\b') {
      if (lVar12 == 0) {
        if (param_1 != 0) {
          pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 3);
          do {
            if ((((ushort)*param_4 == *(ushort *)(param_5 + 0x33a)) &&
                ((ushort)param_4[1] == *(ushort *)(param_5 + 0x33c))) &&
               ((ushort)param_4[2] == *(ushort *)(param_5 + 0x33e))) {
              *param_4 = (byte)*(undefined2 *)(param_5 + 0x2c2);
              param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c4);
              param_4[2] = (byte)*(undefined2 *)(param_5 + 0x2c6);
            }
            param_4 = param_4 + 3;
          } while (param_4 != pbVar1);
        }
      }
      else if (param_1 != 0) {
        pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 3);
        do {
          if (*(ushort *)(param_5 + 0x33a) == (ushort)*param_4) {
            bVar7 = param_4[2];
            if ((*(ushort *)(param_5 + 0x33c) != (ushort)param_4[1]) ||
               (*(ushort *)(param_5 + 0x33e) != (ushort)bVar7)) goto LAB_00960a2c;
            *param_4 = (byte)*(undefined2 *)(param_5 + 0x2c2);
            param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c4);
            param_4[2] = (byte)*(undefined2 *)(param_5 + 0x2c6);
          }
          else {
            bVar7 = param_4[2];
LAB_00960a2c:
            *param_4 = *(byte *)(lVar12 + (ulong)*param_4);
            param_4[1] = *(byte *)(lVar12 + (ulong)param_4[1]);
            param_4[2] = *(byte *)(lVar12 + (ulong)bVar7);
          }
          param_4 = param_4 + 3;
        } while (param_4 != pbVar1);
      }
    }
    else if (lVar11 == 0) {
      if (param_1 != 0) {
        pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 6);
        do {
          if (((*(short *)(param_5 + 0x33a) == CONCAT11(*param_4,param_4[1])) &&
              (*(short *)(param_5 + 0x33c) == CONCAT11(param_4[2],param_4[3]))) &&
             (*(short *)(param_5 + 0x33e) == CONCAT11(param_4[4],param_4[5]))) {
            *param_4 = *(byte *)(param_5 + 0x2c3);
            param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c2);
            param_4[2] = *(byte *)(param_5 + 0x2c5);
            param_4[3] = (byte)*(undefined2 *)(param_5 + 0x2c4);
            param_4[4] = *(byte *)(param_5 + 0x2c7);
            param_4[5] = (byte)*(undefined2 *)(param_5 + 0x2c6);
          }
          param_4 = param_4 + 6;
        } while (param_4 != pbVar1);
      }
    }
    else if (param_1 != 0) {
      pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 6);
      do {
        if (((*(short *)(param_5 + 0x33a) == CONCAT11(*param_4,param_4[1])) &&
            (*(short *)(param_5 + 0x33c) == CONCAT11(param_4[2],param_4[3]))) &&
           (*(short *)(param_5 + 0x33e) == CONCAT11(param_4[4],param_4[5]))) {
          *param_4 = *(byte *)(param_5 + 0x2c3);
          param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c2);
          param_4[2] = *(byte *)(param_5 + 0x2c5);
          param_4[3] = (byte)*(undefined2 *)(param_5 + 0x2c4);
          param_4[4] = *(byte *)(param_5 + 0x2c7);
          param_4[5] = (byte)*(undefined2 *)(param_5 + 0x2c6);
        }
        else {
          uVar3 = *(undefined2 *)
                   (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[1] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)*param_4 * 2);
          param_4[1] = (byte)uVar3;
          *param_4 = (byte)((ushort)uVar3 >> 8);
          uVar3 = *(undefined2 *)
                   (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[3] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)param_4[2] * 2);
          param_4[3] = (byte)uVar3;
          param_4[2] = (byte)((ushort)uVar3 >> 8);
          uVar3 = *(undefined2 *)
                   (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[5] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)param_4[4] * 2);
          param_4[5] = (byte)uVar3;
          param_4[4] = (byte)((ushort)uVar3 >> 8);
        }
        param_4 = param_4 + 6;
      } while (param_4 != pbVar1);
    }
    break;
  case 4:
    if (*param_3 == '\b') {
      if ((lVar16 == 0 || lVar15 == 0) || (lVar12 == 0)) {
        if (param_1 != 0) {
          pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 2);
          do {
            bVar7 = param_4[1];
            if (bVar7 == 0) {
              *param_4 = (byte)*(undefined2 *)(param_5 + 0x2c8);
            }
            else if (bVar7 != 0xff) {
              uVar6 = (uint)(ulong)bVar7 * (uint)*param_4 + 0x80 +
                      (0xff - (uint)(ulong)bVar7) * (uint)*(ushort *)(param_5 + 0x2c8) & 0xffff;
              *param_4 = (byte)(uVar6 + (uVar6 >> 8) >> 8);
            }
            param_4 = param_4 + 2;
          } while (param_4 != pbVar1);
        }
      }
      else if (param_1 != 0) {
        pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 2);
        if (uVar10 == 0) {
          do {
            bVar7 = param_4[1];
            if (bVar7 == 0xff) {
              *param_4 = *(byte *)(lVar12 + (ulong)*param_4);
            }
            else if (bVar7 == 0) {
              *param_4 = (byte)*(undefined2 *)(param_5 + 0x2c8);
            }
            else {
              uVar6 = (0xff - (uint)(ulong)bVar7) * (uint)*(ushort *)(param_5 + 0x2d2) + 0x80 +
                      (uint)(ulong)bVar7 * (uint)*(byte *)(lVar15 + (ulong)*param_4) & 0xffff;
              *param_4 = *(byte *)(lVar16 + ((ulong)(uVar6 + (uVar6 >> 8) >> 8) & 0xff));
            }
            param_4 = param_4 + 2;
          } while (param_4 != pbVar1);
        }
        else {
          do {
            bVar7 = param_4[1];
            if (bVar7 == 0xff) {
              *param_4 = *(byte *)(lVar12 + (ulong)*param_4);
            }
            else if (bVar7 == 0) {
              *param_4 = (byte)*(undefined2 *)(param_5 + 0x2c8);
            }
            else {
              uVar6 = (0xff - (uint)(ulong)bVar7) * (uint)*(ushort *)(param_5 + 0x2d2) + 0x80 +
                      (uint)(ulong)bVar7 * (uint)*(byte *)(lVar15 + (ulong)*param_4) & 0xffff;
              *param_4 = (byte)(uVar6 + (uVar6 >> 8) >> 8);
            }
            param_4 = param_4 + 2;
          } while (param_4 != pbVar1);
        }
      }
    }
    else if ((lVar14 == 0 || lVar11 == 0) || (lVar13 == 0)) {
      if (param_1 != 0) {
        pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 4);
        do {
          uVar6 = (uint)CONCAT11(param_4[2],param_4[3]);
          if (uVar6 == 0) {
            *param_4 = *(byte *)(param_5 + 0x2c9);
            param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c8);
          }
          else if (uVar6 != 0xffff) {
            uVar6 = uVar6 * CONCAT11(*param_4,param_4[1]) + 0x8000 +
                    (0xffff - uVar6) * (uint)*(ushort *)(param_5 + 0x2c8);
            iVar4 = uVar6 + (uVar6 >> 0x10);
            param_4[1] = (byte)((uint)iVar4 >> 0x10);
            *param_4 = (byte)((uint)iVar4 >> 0x18);
          }
          param_4 = param_4 + 4;
        } while (param_4 != pbVar1);
      }
    }
    else if (param_1 != 0) {
      pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 4);
      do {
        uVar8 = (uint)CONCAT11(param_4[2],param_4[3]);
        if (uVar8 == 0xffff) {
          uVar3 = *(undefined2 *)
                   (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[1] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)*param_4 * 2);
          param_4[1] = (byte)uVar3;
          *param_4 = (byte)((ushort)uVar3 >> 8);
        }
        else if (uVar8 == 0) {
          *param_4 = *(byte *)(param_5 + 0x2c9);
          param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c8);
        }
        else {
          uVar8 = (0xffff - uVar8) * (uint)*(ushort *)(param_5 + 0x2d2) + 0x8000 +
                  *(ushort *)
                   (*(long *)(lVar13 + (long)((int)(uint)(ulong)param_4[1] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)*param_4 * 2) * uVar8;
          uVar8 = uVar8 + (uVar8 >> 0x10);
          uVar2 = (ushort)(uVar8 >> 0x10);
          if (uVar10 == 0) {
            uVar2 = *(ushort *)
                     (*(long *)(lVar14 + (long)((int)(uVar8 >> 0x10 & 0xff) >> (uVar6 & 0x1f)) * 8)
                     + (ulong)(uVar2 >> 8) * 2);
          }
          param_4[1] = (byte)uVar2;
          *param_4 = (byte)(uVar2 >> 8);
        }
        param_4 = param_4 + 4;
      } while (param_4 != pbVar1);
    }
    break;
  case 6:
    if (*param_3 == '\b') {
      if ((lVar16 == 0 || lVar15 == 0) || (lVar12 == 0)) {
        if (param_1 != 0) {
          pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 4);
          do {
            bVar7 = param_4[3];
            if (bVar7 == 0) {
              *param_4 = (byte)*(undefined2 *)(param_5 + 0x2c2);
              param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c4);
              param_4[2] = (byte)*(undefined2 *)(param_5 + 0x2c6);
            }
            else if (bVar7 != 0xff) {
              uVar2 = (ushort)bVar7;
              uVar6 = 0xff - uVar2;
              uVar10 = uVar6 & 0xffff;
              uVar8 = (uint)uVar2 * (uint)*param_4 + 0x80 + uVar10 * *(ushort *)(param_5 + 0x2c2) &
                      0xffff;
              *param_4 = (byte)(uVar8 + (uVar8 >> 8) >> 8);
              uVar10 = (uint)uVar2 * (uint)(ulong)param_4[1] + 0x80 + uVar10 * *(ushort *)(param_5 + 0x2c4)
                       & 0xffff;
              param_4[1] = (byte)(uVar10 + (uVar10 >> 8) >> 8);
              uVar6 = (uint)uVar2 * (uint)(ulong)param_4[2] + 0x80 +
                      (uVar6 & 0xffff) * (uint)*(ushort *)(param_5 + 0x2c6) & 0xffff;
              param_4[2] = (byte)(uVar6 + (uVar6 >> 8) >> 8);
            }
            param_4 = param_4 + 4;
          } while (param_4 != pbVar1);
        }
      }
      else if (param_1 != 0) {
        pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 4);
        do {
          bVar7 = param_4[3];
          if (bVar7 == 0xff) {
            *param_4 = *(byte *)(lVar12 + (ulong)*param_4);
            param_4[1] = *(byte *)(lVar12 + (ulong)param_4[1]);
            param_4[2] = *(byte *)(lVar12 + (ulong)param_4[2]);
          }
          else if (bVar7 == 0) {
            *param_4 = (byte)*(undefined2 *)(param_5 + 0x2c2);
            param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c4);
            param_4[2] = (byte)*(undefined2 *)(param_5 + 0x2c6);
          }
          else {
            uVar2 = (ushort)bVar7;
            uVar8 = 0xff - uVar2;
            uVar9 = uVar8 & 0xffff;
            uVar6 = uVar9 * *(ushort *)(param_5 + 0x2cc) + 0x80 +
                    (uint)uVar2 * (uint)*(byte *)(lVar15 + (ulong)*param_4) & 0xffff;
            uVar6 = uVar6 + (uVar6 >> 8);
            bVar7 = (byte)(uVar6 >> 8);
            if (uVar10 == 0) {
              bVar7 = *(byte *)(lVar16 + ((ulong)(uVar6 >> 8) & 0xff));
            }
            *param_4 = bVar7;
            uVar6 = uVar9 * *(ushort *)(param_5 + 0x2ce) + 0x80 +
                    (uint)uVar2 * (uint)*(byte *)(lVar15 + (ulong)param_4[1]) & 0xffff;
            uVar6 = uVar6 + (uVar6 >> 8);
            bVar7 = (byte)(uVar6 >> 8);
            if (uVar10 == 0) {
              bVar7 = *(byte *)(lVar16 + ((ulong)(uVar6 >> 8) & 0xff));
            }
            param_4[1] = bVar7;
            uVar6 = (uVar8 & 0xffff) * (uint)*(ushort *)(param_5 + 0x2d0) + 0x80 +
                    (uint)uVar2 * (uint)*(byte *)(lVar15 + (ulong)param_4[2]) & 0xffff;
            uVar6 = uVar6 + (uVar6 >> 8);
            bVar7 = (byte)(uVar6 >> 8);
            if (uVar10 == 0) {
              bVar7 = *(byte *)(lVar16 + ((ulong)(uVar6 >> 8) & 0xff));
            }
            param_4[2] = bVar7;
          }
          param_4 = param_4 + 4;
        } while (param_4 != pbVar1);
      }
    }
    else if ((lVar14 == 0 || lVar11 == 0) || (lVar13 == 0)) {
      if (param_1 != 0) {
        pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 8);
        do {
          uVar6 = (uint)CONCAT11(param_4[6],param_4[7]);
          if (uVar6 == 0) {
            *param_4 = *(byte *)(param_5 + 0x2c3);
            param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c2);
            param_4[2] = *(byte *)(param_5 + 0x2c5);
            param_4[3] = (byte)*(undefined2 *)(param_5 + 0x2c4);
            param_4[4] = *(byte *)(param_5 + 0x2c7);
            param_4[5] = (byte)*(undefined2 *)(param_5 + 0x2c6);
          }
          else if (uVar6 != 0xffff) {
            iVar5 = 0xffff - uVar6;
            uVar10 = uVar6 * CONCAT11(*param_4,param_4[1]) + 0x8000 +
                     iVar5 * (uint)*(ushort *)(param_5 + 0x2c2);
            iVar4 = uVar10 + (uVar10 >> 0x10);
            param_4[1] = (byte)((uint)iVar4 >> 0x10);
            *param_4 = (byte)((uint)iVar4 >> 0x18);
            uVar10 = (decltype(uVar10))CONCAT11(param_4[2],param_4[3]) * uVar6 + 0x8000 +
                     iVar5 * (uint)*(ushort *)(param_5 + 0x2c4);
            iVar4 = uVar10 + (uVar10 >> 0x10);
            param_4[3] = (byte)((uint)iVar4 >> 0x10);
            param_4[2] = (byte)((uint)iVar4 >> 0x18);
            uVar6 = (decltype(uVar6))CONCAT11(param_4[4],param_4[5]) * uVar6 + 0x8000 +
                    iVar5 * (uint)*(ushort *)(param_5 + 0x2c6);
            iVar4 = uVar6 + (uVar6 >> 0x10);
            param_4[5] = (byte)((uint)iVar4 >> 0x10);
            param_4[4] = (byte)((uint)iVar4 >> 0x18);
          }
          param_4 = param_4 + 8;
        } while (param_4 != pbVar1);
      }
    }
    else if (param_1 != 0) {
      pbVar1 = (byte *)(param_4 + ((ulong)(param_1 - 1) + 1) * 8);
      do {
        uVar8 = (uint)CONCAT11(param_4[6],param_4[7]);
        if (uVar8 == 0xffff) {
          uVar3 = *(undefined2 *)
                   (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[1] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)*param_4 * 2);
          param_4[1] = (byte)uVar3;
          *param_4 = (byte)((ushort)uVar3 >> 8);
          uVar3 = *(undefined2 *)
                   (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[3] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)param_4[2] * 2);
          param_4[3] = (byte)uVar3;
          param_4[2] = (byte)((ushort)uVar3 >> 8);
          uVar3 = *(undefined2 *)
                   (*(long *)(lVar11 + (long)((int)(uint)(ulong)param_4[5] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)param_4[4] * 2);
          param_4[5] = (byte)uVar3;
          param_4[4] = (byte)((ushort)uVar3 >> 8);
        }
        else if (uVar8 == 0) {
          *param_4 = *(byte *)(param_5 + 0x2c3);
          param_4[1] = (byte)*(undefined2 *)(param_5 + 0x2c2);
          param_4[2] = *(byte *)(param_5 + 0x2c5);
          param_4[3] = (byte)*(undefined2 *)(param_5 + 0x2c4);
          param_4[4] = *(byte *)(param_5 + 0x2c7);
          param_4[5] = (byte)*(undefined2 *)(param_5 + 0x2c6);
        }
        else {
          iVar4 = 0xffff - uVar8;
          uVar9 = iVar4 * (uint)*(ushort *)(param_5 + 0x2cc) + 0x8000 +
                  *(ushort *)
                   (*(long *)(lVar13 + (long)((int)(uint)(ulong)param_4[1] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)*param_4 * 2) * uVar8;
          uVar9 = uVar9 + (uVar9 >> 0x10);
          uVar2 = (ushort)(uVar9 >> 0x10);
          if (uVar10 == 0) {
            uVar2 = *(ushort *)
                     (*(long *)(lVar14 + (long)((int)(uVar9 >> 0x10 & 0xff) >> (uVar6 & 0x1f)) * 8)
                     + (ulong)(uVar2 >> 8) * 2);
          }
          param_4[1] = (byte)uVar2;
          *param_4 = (byte)(uVar2 >> 8);
          uVar9 = iVar4 * (uint)*(ushort *)(param_5 + 0x2ce) + 0x8000 +
                  *(ushort *)
                   (*(long *)(lVar13 + (long)((int)(uint)(ulong)param_4[3] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)param_4[2] * 2) * uVar8;
          uVar9 = uVar9 + (uVar9 >> 0x10);
          uVar2 = (ushort)(uVar9 >> 0x10);
          if (uVar10 == 0) {
            uVar2 = *(ushort *)
                     (*(long *)(lVar14 + (long)((int)(uVar9 >> 0x10 & 0xff) >> (uVar6 & 0x1f)) * 8)
                     + (ulong)(uVar2 >> 8) * 2);
          }
          param_4[3] = (byte)uVar2;
          param_4[2] = (byte)(uVar2 >> 8);
          uVar8 = iVar4 * (uint)*(ushort *)(param_5 + 0x2d0) + 0x8000 +
                  *(ushort *)
                   (*(long *)(lVar13 + (long)((int)(uint)(ulong)param_4[5] >> (uVar6 & 0x1f)) * 8) +
                   (ulong)param_4[4] * 2) * uVar8;
          uVar8 = uVar8 + (uVar8 >> 0x10);
          uVar2 = (ushort)(uVar8 >> 0x10);
          if (uVar10 == 0) {
            uVar2 = *(ushort *)
                     (*(long *)(lVar14 + (long)((int)(uVar8 >> 0x10 & 0xff) >> (uVar6 & 0x1f)) * 8)
                     + (ulong)(uVar2 >> 8) * 2);
          }
          param_4[5] = (byte)uVar2;
          param_4[4] = (byte)(uVar2 >> 8);
        }
        param_4 = param_4 + 8;
      } while (param_4 != pbVar1);
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_FUN_00960480_860480(0x860480UL, (void *)static_cast<void (*)(uint, undefined1, char *, byte *, long)>(&lift_c_FUN_00960480));
