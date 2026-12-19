#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_009bc9b0(...) LIFT_C_LABEL("FUN_009bc9b0");
long FUN_009c2608(...) LIFT_C_LABEL("FUN_009c2608");
namespace switchD_009ba13c { const short switchdataD_00a6d6c0[31] = {974, 596, 411, 905, 266, 626, 629, 635, 641, 0, 50, 74, 76, 673, 724, 762, 764, 803, 839, 167, 169, 913, 220, 908, 141, 916, -91, 924, 289, 911, 409}; }
// inflate @ 0x9b9f24

/* WARNING: Type propagation algorithm not settling */

int lift_c_inflate(long *param_1,int param_2) LIFT_C_LABEL("inflate");
int lift_c_inflate(long *param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  long lVar7;
  void *pvVar8;
  byte *pbVar9;
  undefined8 *puVar10;
  undefined8 uVar11;
  ulong uVar12;
  undefined1 *puVar13;
  uint uVar14;
  long lVar15;
  ulong uVar16;
  undefined2 uVar17;
  uint uVar18;
  uint uVar19;
  undefined1 *puVar20;
  int iVar21;
  undefined1 *__dest;
  uint uVar22;
  undefined1 *puVar23;
  uint uVar24;
  undefined8 *puVar25;
  uint uVar26;
  uint uVar27;
  ulong uVar28;
  long lVar29;
  uint *puVar30;
  ulong uVar31;
  byte *__src;
  uint uVar32;
  uint uVar33;
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_6;
  undefined1 local_5;
  
  if (((param_1 == (long *)0x0) || (puVar30 = (uint *)param_1[7], puVar30 == (uint *)0x0)) ||
     (__dest = (undefined1 *)param_1[3], __dest == (undefined1 *)0x0)) {
    return -2;
  }
  __src = (byte *)*param_1;
  if (__src == (byte *)0x0) {
    if ((int)param_1[1] != 0) {
      return -2;
    }
    uVar33 = 0;
  }
  else {
    uVar33 = *(uint *)(param_1 + 1);
  }
  uVar18 = *puVar30;
  if (uVar18 == 0xb) {
    uVar18 = 0xc;
    *puVar30 = 0xc;
  }
  uVar32 = *(uint *)(param_1 + 4);
  uVar31 = *(ulong *)(puVar30 + 0x12);
  uVar28 = (ulong)puVar30[0x14];
  iVar6 = 0;
  uVar27 = uVar33;
  uVar22 = uVar32;
LAB_009b9fac:
  if (0x1e < uVar18) {
    return -2;
  }
LAB_009ba130:
  uVar5 = (uint)uVar28;
  pbVar9 = (byte *)(__src);
  switch((long)(short)(switchD_009ba13c::switchdataD_00a6d6c0)[uVar18] * 4 + 0x9ba140) {
  case 0x9b9fd4:
    uVar18 = 0;
    if (puVar30[2] != 0) {
      if (uVar5 < 0x20) {
        if (uVar27 == 0) break;
        uVar18 = uVar5 + 8;
        pbVar9 = (byte *)(__src + 1);
        uVar31 = uVar31 + ((ulong)*__src << (uVar28 & 0x3f));
        if (uVar18 < 0x20) {
          if (uVar27 - 1 == 0) {
LAB_009bbf0c:
            uVar27 = 0;
            __src = (byte *)(pbVar9);
            uVar5 = uVar18;
            break;
          }
          uVar26 = uVar5 + 0x10;
          uVar31 = uVar31 + ((ulong)__src[1] << ((ulong)uVar18 & 0x3f));
          if (uVar26 < 0x20) {
            if (uVar27 - 2 == 0) {
              uVar27 = 0;
              __src = (byte *)(__src + 2);
              uVar5 = uVar26;
              break;
            }
            uVar18 = uVar5 + 0x18;
            pbVar9 = (byte *)(__src + 3);
            uVar31 = uVar31 + ((ulong)__src[2] << ((ulong)uVar26 & 0x3f));
            if (uVar18 < 0x20) {
              if (uVar27 - 3 == 0) goto LAB_009bbf0c;
              uVar31 = uVar31 + ((ulong)__src[3] << ((ulong)uVar18 & 0x3f));
              uVar28 = (ulong)(uVar5 + 0x20);
              __src = (byte *)(__src + 4);
              uVar27 = uVar27 - 4;
            }
            else {
              uVar28 = (ulong)uVar18;
              __src = (byte *)(pbVar9);
              uVar27 = uVar27 - 3;
            }
          }
          else {
            uVar28 = (ulong)uVar26;
            __src = (byte *)(__src + 2);
            uVar27 = uVar27 - 2;
          }
        }
        else {
          uVar28 = (ulong)uVar18;
          __src = (byte *)(pbVar9);
          uVar27 = uVar27 - 1;
        }
      }
      uVar12 = (ulong)(uVar22 - uVar32);
      lVar29 = *(long *)(puVar30 + 8);
      param_1[5] = param_1[5] + uVar12;
      *(ulong *)(puVar30 + 8) = lVar29 + uVar12;
      if (uVar22 - uVar32 != 0) {
        if (puVar30[4] == 0) {
          lVar29 = (decltype(lVar29))adler32(*(undefined8 *)(puVar30 + 6),(long)__dest - uVar12,uVar12);
        }
        else {
          lVar29 = (decltype(lVar29))crc32(*(undefined8 *)(puVar30 + 6),(long)__dest - uVar12,uVar12);
        }
        *(long *)(puVar30 + 6) = lVar29;
        param_1[0xc] = lVar29;
      }
      uVar12 = uVar31;
      if (puVar30[4] == 0) {
        uVar12 = (uVar31 >> 8 & 0xff00) + (uVar31 >> 0x18 & 0xff) + (uVar31 & 0xff00) * 0x100 +
                 (uVar31 & 0xff) * 0x1000000;
      }
      uVar22 = uVar32;
      if (uVar12 != *(ulong *)(puVar30 + 6)) {
        uVar18 = 0x1d;
        param_1[6] = (long)"incorrect data check";
        *puVar30 = 0x1d;
        goto LAB_009ba130;
      }
      uVar18 = puVar30[2];
      uVar28 = 0;
      uVar31 = 0;
    }
    *puVar30 = 0x1b;
    uVar12 = uVar28;
    goto LAB_009bafb4;
  case 0x9ba140:
    if (0x1f < uVar5) goto LAB_009ba1d0;
    if (uVar27 == 0) break;
    uVar26 = uVar5 + 8;
    pbVar9 = (byte *)(__src + 1);
    uVar31 = uVar31 + ((ulong)*__src << (uVar28 & 0x3f));
    if (0x1f < uVar26) {
      uVar27 = uVar27 - 1;
      goto LAB_009ba1d0;
    }
    if (uVar27 - 1 == 0) goto LAB_009bbcac;
    uVar18 = uVar5 + 0x10;
    uVar28 = (ulong)uVar18;
    pbVar9 = (byte *)(__src + 2);
    uVar31 = uVar31 + ((ulong)__src[1] << ((ulong)uVar26 & 0x3f));
    if (0x1f < uVar18) {
      uVar27 = uVar27 - 2;
LAB_009ba1d0:
      uVar28 = 0;
      lVar29 = (uVar31 >> 8 & 0xff00) + (uVar31 >> 0x18 & 0xff) + (uVar31 & 0xff00) * 0x100 +
               (uVar31 & 0xff) * 0x1000000;
      *(long *)(puVar30 + 6) = lVar29;
      param_1[0xc] = lVar29;
      uVar31 = 0;
      *puVar30 = 10;
      goto switchD_009ba13c_caseD_9ba208;
    }
    if (uVar27 - 2 != 0) {
      uVar18 = uVar5 + 0x18;
      pbVar9 = (byte *)(__src + 3);
      uVar31 = uVar31 + ((ulong)__src[2] << (uVar28 & 0x3f));
      if (uVar18 < 0x20) {
        if (uVar27 - 3 == 0) goto LAB_009bb9d8;
        pbVar9 = (byte *)(__src + 4);
        uVar31 = uVar31 + ((ulong)__src[3] << ((ulong)uVar18 & 0x3f));
        uVar27 = uVar27 - 4;
      }
      else {
        uVar27 = uVar27 - 3;
      }
      goto LAB_009ba1d0;
    }
    goto LAB_009bb9d8;
  case 0x9ba208:
switchD_009ba13c_caseD_9ba208:
    if (puVar30[3] == 0) {
      param_1[3] = (long)__dest;
      *(uint *)(param_1 + 4) = uVar32;
      *param_1 = (long)pbVar9;
      *(uint *)(param_1 + 1) = uVar27;
      *(ulong *)(puVar30 + 0x12) = uVar31;
      puVar30[0x14] = (uint)uVar28;
      return 2;
    }
    lVar29 = (decltype(lVar29))adler32(0,0,0);
    *(long *)(puVar30 + 6) = lVar29;
    param_1[0xc] = lVar29;
    *puVar30 = 0xb;
  case 0x9ba268:
    __src = (byte *)(pbVar9);
    uVar5 = (uint)uVar28;
    if (1 < param_2 - 5U) {
switchD_009ba13c_caseD_9ba270:
      uVar5 = (uint)uVar28;
      if (puVar30[1] == 0) {
        if (uVar5 < 3) {
          if (uVar27 == 0) break;
          bVar1 = *__src;
          uVar27 = uVar27 - 1;
          __src = (byte *)(__src + 1);
          uVar5 = uVar5 + 8;
          uVar31 = uVar31 + ((ulong)bVar1 << (uVar28 & 0x3f));
        }
        uVar18 = (uint)(uVar31 >> 1) & 3;
        puVar30[1] = (uint)uVar31 & 1;
        if (uVar18 == 2) {
          uVar18 = 0x10;
          *puVar30 = 0x10;
        }
        else if (uVar18 == 3) {
          uVar18 = 0x1d;
          param_1[6] = (long)"invalid block type";
          *puVar30 = 0x1d;
        }
        else if (uVar18 == 1) {
          uVar18 = 0x13;
          *(undefined **)(puVar30 + 0x1a) = (undefined *)&DAT_00a6df00;
          *(undefined **)(puVar30 + 0x18) = (undefined *)&DAT_00a6d700;
          puVar30[0x1c] = 9;
          puVar30[0x1d] = 5;
          *puVar30 = 0x13;
          if (param_2 == 6) {
            uVar31 = uVar31 >> 3;
            uVar5 = uVar5 - 3;
            break;
          }
        }
        else {
          uVar18 = 0xd;
          *puVar30 = 0xd;
        }
        uVar31 = uVar31 >> 3;
        uVar28 = (ulong)(uVar5 - 3);
        goto LAB_009b9fac;
      }
      uVar18 = 0x1a;
      uVar31 = uVar31 >> (uVar5 & 7);
      uVar28 = (ulong)(uVar5 & 0xfffffff8);
      *puVar30 = 0x1a;
      goto LAB_009ba130;
    }
    break;
  case 0x9ba270:
    goto switchD_009ba13c_caseD_9ba270;
  case 0x9ba374:
    goto switchD_009ba13c_caseD_9ba374;
  case 0x9ba3dc:
    goto switchD_009ba13c_caseD_9ba3dc;
  case 0x9ba3e4:
    goto switchD_009ba13c_caseD_9ba3e4;
  case 0x9ba4b0:
    goto switchD_009ba13c_caseD_9ba4b0;
  case 0x9ba568:
    uVar18 = puVar30[4];
    if ((uVar18 >> 10 & 1) != 0) goto joined_r0x009ba578;
LAB_009ba850:
    uVar12 = (ulong)uVar18;
    if (*(long *)(puVar30 + 10) == 0) {
      uVar18 = 0;
    }
    else {
      *(undefined8 *)(*(long *)(puVar30 + 10) + 0x18) = 0;
      uVar12 = (ulong)uVar18;
      uVar18 = uVar18 & 0x400;
    }
LAB_009ba864:
    *puVar30 = 5;
LAB_009ba86c:
    uVar5 = (uint)uVar12;
    if (uVar18 != 0) {
      uVar26 = puVar30[0x15];
      uVar18 = uVar27;
      if (uVar26 < uVar27) {
        uVar18 = uVar26;
      }
      uVar12 = (ulong)uVar18;
      if (uVar18 != 0) {
        lVar29 = *(long *)(puVar30 + 10);
        if ((lVar29 != 0) && (*(long *)(lVar29 + 0x18) != 0)) {
          uVar26 = *(int *)(lVar29 + 0x20) - uVar26;
          if (*(uint *)(lVar29 + 0x24) < uVar18 + uVar26) {
            uVar16 = (ulong)(*(uint *)(lVar29 + 0x24) - uVar26);
          }
          else {
            uVar16 = uVar12;
          }
          memcpy((void *)(*(long *)(lVar29 + 0x18) + (ulong)uVar26),__src,uVar16);
          uVar5 = puVar30[4];
        }
        if ((uVar5 >> 9 & 1) != 0) {
          uVar11 = (decltype(uVar11))crc32(*(undefined8 *)(puVar30 + 6),__src,uVar12);
          *(undefined8 *)(puVar30 + 6) = uVar11;
        }
        uVar27 = uVar27 - uVar18;
        __src = (byte *)(__src + uVar12);
        uVar26 = puVar30[0x15] - uVar18;
        puVar30[0x15] = uVar26;
      }
      uVar5 = (uint)uVar28;
      if (uVar26 != 0) break;
      uVar12 = (ulong)puVar30[4];
    }
    puVar30[0x15] = 0;
    *puVar30 = 6;
    uVar18 = (uint)uVar12;
joined_r0x009bab18:
    if ((uVar18 >> 0xb & 1) != 0) {
      uVar5 = (uint)uVar28;
      if (uVar27 != 0) {
        uVar18 = 0;
        do {
          lVar29 = *(long *)(puVar30 + 10);
          uVar26 = uVar18 + 1;
          bVar1 = __src[uVar18];
          if (((lVar29 != 0) && (lVar7 = *(long *)(lVar29 + 0x28), lVar7 != 0)) &&
             (uVar18 = puVar30[0x15], uVar18 < *(uint *)(lVar29 + 0x30))) {
            puVar30[0x15] = uVar18 + 1;
            *(byte *)(lVar7 + (ulong)uVar18) = bVar1;
          }
        } while ((bVar1 != 0) && (uVar18 = uVar26, uVar26 < uVar27));
        if ((puVar30[4] >> 9 & 1) != 0) {
          uVar11 = (decltype(uVar11))crc32(*(undefined8 *)(puVar30 + 6),__src,uVar26);
          *(undefined8 *)(puVar30 + 6) = uVar11;
        }
        uVar27 = uVar27 - uVar26;
        __src = (byte *)(__src + uVar26);
        if (bVar1 == 0) {
          uVar12 = (ulong)puVar30[4];
          goto LAB_009ba99c;
        }
      }
      break;
    }
    if (*(long *)(puVar30 + 10) != 0) {
      *(undefined8 *)(*(long *)(puVar30 + 10) + 0x28) = 0;
    }
LAB_009ba99c:
    puVar30[0x15] = 0;
    *puVar30 = 7;
    uVar18 = (uint)uVar12;
joined_r0x009bab30:
    if ((uVar18 >> 0xc & 1) == 0) {
      if (*(long *)(puVar30 + 10) != 0) {
        *(undefined8 *)(*(long *)(puVar30 + 10) + 0x38) = 0;
      }
LAB_009baa14:
      *puVar30 = 8;
      uVar18 = (uint)uVar12;
joined_r0x009bab48:
      if ((uVar18 >> 9 & 1) != 0) {
        uVar5 = (uint)uVar28;
        if (uVar5 < 0x10) {
          if (uVar27 == 0) break;
          uVar18 = uVar5 + 8;
          pbVar9 = (byte *)(__src + 1);
          uVar31 = uVar31 + ((ulong)*__src << (uVar28 & 0x3f));
          if (uVar18 < 0x10) {
            if (uVar27 - 1 == 0) {
LAB_009bb1a8:
              uVar27 = 0;
              __src = (byte *)(pbVar9);
              uVar5 = uVar18;
              break;
            }
            uVar31 = uVar31 + ((ulong)__src[1] << ((ulong)uVar18 & 0x3f));
            __src = (byte *)(__src + 2);
            uVar28 = (ulong)(uVar5 + 0x10);
            uVar27 = uVar27 - 2;
          }
          else {
            __src = (byte *)(pbVar9);
            uVar28 = (ulong)uVar18;
            uVar27 = uVar27 - 1;
          }
        }
        if ((ushort)puVar30[6] != uVar31) {
          uVar18 = 0x1d;
          param_1[6] = (long)"header crc mismatch";
          *puVar30 = 0x1d;
          goto LAB_009ba130;
        }
        uVar28 = 0;
        uVar31 = 0;
      }
      lVar29 = *(long *)(puVar30 + 10);
      if (lVar29 != 0) {
        *(uint *)(lVar29 + 0x44) = (uint)(uVar12 >> 9) & 1;
        *(undefined4 *)(lVar29 + 0x48) = 1;
      }
      lVar29 = (decltype(lVar29))crc32(0,0,0);
      *(long *)(puVar30 + 6) = lVar29;
      param_1[0xc] = lVar29;
      uVar18 = 0xb;
      *puVar30 = 0xb;
      goto LAB_009ba130;
    }
    uVar5 = (uint)uVar28;
    if (uVar27 != 0) {
      uVar18 = 0;
      do {
        lVar29 = *(long *)(puVar30 + 10);
        uVar26 = uVar18 + 1;
        bVar1 = __src[uVar18];
        if (((lVar29 != 0) && (lVar7 = *(long *)(lVar29 + 0x38), lVar7 != 0)) &&
           (uVar18 = puVar30[0x15], uVar18 < *(uint *)(lVar29 + 0x40))) {
          puVar30[0x15] = uVar18 + 1;
          *(byte *)(lVar7 + (ulong)uVar18) = bVar1;
        }
      } while ((bVar1 != 0) && (uVar18 = uVar26, uVar26 < uVar27));
      if ((puVar30[4] >> 9 & 1) != 0) {
        uVar11 = (decltype(uVar11))crc32(*(undefined8 *)(puVar30 + 6),__src,uVar26);
        *(undefined8 *)(puVar30 + 6) = uVar11;
      }
      uVar27 = uVar27 - uVar26;
      __src = (byte *)(__src + uVar26);
      if (bVar1 == 0) {
        uVar12 = (ulong)puVar30[4];
        goto LAB_009baa14;
      }
    }
    break;
  case 0x9ba5c4:
    iVar6 = 1;
    break;
  case 0x9ba7a4:
    return -4;
  case 0x9ba7ac:
    uVar18 = uVar27;
    goto joined_r0x009ba7b0;
  case 0x9baa90:
    if (uVar5 < 0x10) {
      if (uVar27 == 0) break;
      uVar18 = uVar5 + 8;
      uVar31 = uVar31 + ((ulong)*__src << (uVar28 & 0x3f));
      if (uVar18 < 0x10) {
        if (uVar27 - 1 == 0) {
          uVar27 = 0;
          __src = (byte *)(__src + 1);
          uVar5 = uVar18;
          break;
        }
        uVar28 = (ulong)(uVar5 + 0x10);
        uVar31 = uVar31 + ((ulong)__src[1] << ((ulong)uVar18 & 0x3f));
        __src = (byte *)(__src + 2);
        uVar27 = uVar27 - 2;
      }
      else {
        uVar28 = (ulong)uVar18;
        __src = (byte *)(__src + 1);
        uVar27 = uVar27 - 1;
      }
    }
    uVar18 = (uint)uVar31;
    puVar30[4] = uVar18;
    if ((uVar18 & 0xff) == 8) {
      if ((uVar31 & 0xe000) == 0) {
        if (*(uint **)(puVar30 + 10) != (uint *)0x0) {
          **(uint **)(puVar30 + 10) = (uint)(uVar31 >> 8) & 1;
        }
        if ((uVar18 >> 9 & 1) != 0) {
          local_8 = (undefined1)uVar31;
          local_7 = (undefined1)(uVar31 >> 8);
          uVar11 = (decltype(uVar11))crc32(*(undefined8 *)(puVar30 + 6),&local_8,2);
          *(undefined8 *)(puVar30 + 6) = uVar11;
        }
        *puVar30 = 2;
        uVar31 = 0;
        uVar28 = 0;
        uVar18 = uVar27;
        do {
          uVar27 = 0;
          uVar5 = (uint)uVar28;
          if (uVar18 == 0) goto LAB_009ba5c8;
          uVar18 = uVar18 - 1;
          uVar12 = uVar28 & 0x3f;
          uVar5 = (uint)uVar28 + 8;
          uVar28 = (ulong)uVar5;
          uVar31 = uVar31 + ((ulong)*__src << uVar12);
          __src = (byte *)(__src + 1);
joined_r0x009ba7b0:
        } while (uVar5 < 0x20);
        if (*(long *)(puVar30 + 10) != 0) {
          *(ulong *)(*(long *)(puVar30 + 10) + 8) = uVar31;
        }
        if ((puVar30[4] >> 9 & 1) != 0) {
          local_8 = (undefined1)uVar31;
          local_7 = (undefined1)(uVar31 >> 8);
          local_6 = (undefined1)(uVar31 >> 0x10);
          local_5 = (undefined1)(uVar31 >> 0x18);
          uVar11 = (decltype(uVar11))crc32(*(undefined8 *)(puVar30 + 6),&local_8,4);
          *(undefined8 *)(puVar30 + 6) = uVar11;
        }
        uVar31 = 0;
        *puVar30 = 3;
        uVar28 = 0;
        do {
          uVar27 = 0;
          uVar5 = (uint)uVar28;
          if (uVar18 == 0) goto LAB_009ba5c8;
          uVar27 = uVar18 - 1;
          uVar12 = uVar28 & 0x3f;
          uVar5 = (uint)uVar28 + 8;
          uVar28 = (ulong)uVar5;
          uVar31 = uVar31 + ((ulong)*__src << uVar12);
          __src = (byte *)(__src + 1);
joined_r0x009baf68:
          uVar18 = uVar27;
        } while (uVar5 < 0x10);
        lVar29 = *(long *)(puVar30 + 10);
        if (lVar29 != 0) {
          *(uint *)(lVar29 + 0x10) = (uint)uVar31 & 0xff;
          *(int *)(lVar29 + 0x14) = (int)(uVar31 >> 8);
        }
        uVar18 = puVar30[4];
        if ((uVar18 >> 9 & 1) != 0) {
          local_8 = (undefined1)uVar31;
          local_7 = (undefined1)(uVar31 >> 8);
          uVar11 = (decltype(uVar11))crc32(*(undefined8 *)(puVar30 + 6),&local_8,2);
          uVar18 = puVar30[4];
          *(undefined8 *)(puVar30 + 6) = uVar11;
        }
        *puVar30 = 4;
        uVar28 = 0;
        uVar31 = 0;
        uVar26 = uVar27;
        if ((uVar18 >> 10 & 1) == 0) goto LAB_009ba850;
        do {
          uVar27 = 0;
          uVar5 = (uint)uVar28;
          if (uVar26 == 0) goto LAB_009ba5c8;
          uVar27 = uVar26 - 1;
          uVar12 = uVar28 & 0x3f;
          uVar5 = (uint)uVar28 + 8;
          uVar28 = (ulong)uVar5;
          uVar31 = uVar31 + ((ulong)*__src << uVar12);
          __src = (byte *)(__src + 1);
joined_r0x009ba578:
          uVar26 = uVar27;
        } while (uVar5 < 0x10);
        puVar30[0x15] = (uint)uVar31;
        if (*(long *)(puVar30 + 10) != 0) {
          *(uint *)(*(long *)(puVar30 + 10) + 0x20) = (uint)uVar31;
        }
        if ((uVar18 >> 9 & 1) == 0) {
          uVar12 = (ulong)uVar18;
          uVar28 = 0;
          uVar18 = uVar18 & 0x400;
          uVar31 = 0;
        }
        else {
          uVar28 = 0;
          local_8 = (undefined1)uVar31;
          local_7 = (undefined1)(uVar31 >> 8);
          uVar11 = (decltype(uVar11))crc32(*(undefined8 *)(puVar30 + 6),&local_8,2);
          uVar12 = (ulong)puVar30[4];
          uVar31 = 0;
          *(undefined8 *)(puVar30 + 6) = uVar11;
          uVar18 = puVar30[4] & 0x400;
        }
        goto LAB_009ba864;
      }
      uVar18 = 0x1d;
      param_1[6] = (long)"unknown header flags set";
      *puVar30 = 0x1d;
    }
    else {
      uVar18 = 0x1d;
      param_1[6] = (long)"unknown compression method";
      *puVar30 = 0x1d;
    }
    goto LAB_009ba130;
  case 0x9bab08:
    uVar12 = (ulong)puVar30[4];
    uVar18 = puVar30[4] & 0x400;
    goto LAB_009ba86c;
  case 0x9bab14:
    uVar18 = puVar30[4];
    uVar12 = (ulong)uVar18;
    goto joined_r0x009bab18;
  case 0x9bab2c:
    uVar18 = puVar30[4];
    uVar12 = (ulong)uVar18;
    goto joined_r0x009bab30;
  case 0x9bab44:
    uVar18 = puVar30[4];
    uVar12 = (ulong)uVar18;
    goto joined_r0x009bab48;
  case 0x9babc4:
    uVar18 = uVar5 & 0xfffffff8;
    uVar28 = (ulong)uVar18;
    uVar31 = uVar31 >> (uVar5 & 7);
    if (uVar18 < 0x20) {
      uVar5 = uVar18;
      if (uVar27 == 0) break;
      uVar26 = uVar18 + 8;
      pbVar9 = (byte *)(__src + 1);
      uVar31 = uVar31 + ((ulong)*__src << (uVar28 & 0x3f));
      if (uVar26 < 0x20) {
        if (uVar27 - 1 == 0) {
LAB_009bbdd8:
          uVar27 = 0;
          __src = (byte *)(pbVar9);
          uVar5 = uVar26;
          break;
        }
        uVar5 = uVar18 + 0x10;
        uVar31 = uVar31 + ((ulong)__src[1] << ((ulong)uVar26 & 0x3f));
        if (uVar5 < 0x20) {
          if (uVar27 - 2 == 0) {
            uVar27 = 0;
            __src = (byte *)(__src + 2);
            break;
          }
          uVar26 = uVar18 + 0x18;
          pbVar9 = (byte *)(__src + 3);
          uVar31 = uVar31 + ((ulong)__src[2] << ((ulong)uVar5 & 0x3f));
          if (uVar26 < 0x20) {
            if (uVar27 - 3 == 0) goto LAB_009bbdd8;
            uVar31 = uVar31 + ((ulong)__src[3] << ((ulong)uVar26 & 0x3f));
            __src = (byte *)(__src + 4);
            uVar28 = (ulong)(uVar18 + 0x20);
            uVar27 = uVar27 - 4;
          }
          else {
            __src = (byte *)(pbVar9);
            uVar28 = (ulong)uVar26;
            uVar27 = uVar27 - 3;
          }
        }
        else {
          __src = (byte *)(__src + 2);
          uVar28 = (ulong)uVar5;
          uVar27 = uVar27 - 2;
        }
      }
      else {
        __src = (byte *)(pbVar9);
        uVar28 = (ulong)uVar26;
        uVar27 = uVar27 - 1;
      }
    }
    uVar12 = uVar31 & 0xffff;
    if (uVar12 != (uVar31 >> 0x10 ^ 0xffff)) {
      uVar18 = 0x1d;
      param_1[6] = (long)"invalid stored block lengths";
      *puVar30 = 0x1d;
      goto LAB_009ba130;
    }
    puVar30[0x15] = (uint)uVar12;
    *puVar30 = 0xe;
    uVar28 = 0;
    uVar5 = 0;
    uVar31 = 0;
    if (param_2 != 6) goto LAB_009bac94;
    break;
  case 0x9bac90:
    uVar12 = (ulong)puVar30[0x15];
LAB_009bac94:
    uVar18 = (uint)uVar12;
    *puVar30 = 0xf;
    goto LAB_009bac9c;
  case 0x9bad28:
    uVar18 = puVar30[0x15];
LAB_009bac9c:
    if (uVar18 == 0) {
      uVar18 = 0xb;
      *puVar30 = 0xb;
      goto LAB_009ba130;
    }
    uVar26 = uVar27;
    if (uVar18 < uVar27) {
      uVar26 = uVar18;
    }
    if (uVar32 < uVar26) {
      uVar26 = uVar32;
    }
    uVar5 = (uint)uVar28;
    if (uVar26 != 0) {
      uVar12 = (ulong)uVar26;
      uVar27 = uVar27 - uVar26;
      pvVar8 = memcpy(__dest,__src,uVar12);
      uVar32 = uVar32 - uVar26;
      __dest = (undefined1 *)((long)pvVar8 + uVar12);
      uVar18 = *puVar30;
      puVar30[0x15] = puVar30[0x15] - uVar26;
      __src = (byte *)(__src + uVar12);
      goto LAB_009b9fac;
    }
    break;
  case 0x9bad30:
    if (uVar5 < 0xe) {
      if (uVar27 == 0) break;
      uVar18 = uVar5 + 8;
      uVar31 = uVar31 + ((ulong)*__src << (uVar28 & 0x3f));
      if (uVar18 < 0xe) {
        if (uVar27 - 1 == 0) {
          uVar27 = 0;
          __src = (byte *)(__src + 1);
          uVar5 = uVar18;
          break;
        }
        uVar31 = uVar31 + ((ulong)__src[1] << ((ulong)uVar18 & 0x3f));
        __src = (byte *)(__src + 2);
        uVar27 = uVar27 - 2;
        uVar5 = uVar5 + 0x10;
      }
      else {
        __src = (byte *)(__src + 1);
        uVar27 = uVar27 - 1;
        uVar5 = uVar18;
      }
    }
    uVar26 = ((uint)(uVar31 >> 5) & 0x1f) + 1;
    uVar19 = ((uint)uVar31 & 0x1f) + 0x101;
    uVar18 = ((uint)(uVar31 >> 10) & 0xf) + 4;
    puVar30[0x1f] = uVar19;
    puVar30[0x20] = uVar26;
    uVar31 = uVar31 >> 0xe;
    puVar30[0x1e] = uVar18;
    uVar28 = (ulong)(uVar5 - 0xe);
    if ((uVar26 < 0x1f) && (uVar19 < 0x11f)) {
      puVar30[0x21] = 0;
      *puVar30 = 0x11;
      uVar12 = 0;
LAB_009baddc:
      uVar26 = (uint)uVar28;
      uVar14 = (uint)uVar12;
      uVar19 = (uVar18 - 1) - uVar14;
      lVar29 = 0;
      uVar18 = uVar27;
      do {
        uVar5 = (uint)uVar28;
        uVar14 = uVar14 + 1;
        if (uVar26 < 3) {
          uVar27 = 0;
          if (uVar18 == 0) goto LAB_009ba5c8;
          bVar1 = *__src;
          uVar18 = uVar18 - 1;
          __src = (byte *)(__src + 1);
          uVar5 = uVar5 + 8;
          uVar31 = uVar31 + ((ulong)bVar1 << (uVar28 & 0x3f));
        }
        puVar30[0x21] = uVar14;
        lVar7 = lVar29 + 2;
        uVar3 = (ushort)uVar31;
        uVar26 = uVar5 - 3;
        uVar28 = (ulong)uVar26;
        uVar31 = uVar31 >> 3;
        *(ushort *)
         ((long)puVar30 + ((ulong)*(ushort *)((long)&DAT_00a6df80 + uVar12 * 2 + lVar29) + 0x48) * 2
         ) = uVar3 & 7;
        lVar29 = lVar7;
      } while (lVar7 != ((ulong)uVar19 + 1) * 2);
      uVar12 = (ulong)uVar14;
      uVar27 = uVar18;
      goto LAB_009bbcc0;
    }
    uVar18 = 0x1d;
    param_1[6] = (long)"too many length or distance symbols";
    *puVar30 = 0x1d;
    goto LAB_009ba130;
  case 0x9badcc:
    uVar18 = puVar30[0x1e];
    uVar12 = (ulong)puVar30[0x21];
    if (puVar30[0x21] < uVar18) goto LAB_009baddc;
LAB_009bbcc0:
    if ((uint)uVar12 < 0x13) {
      lVar29 = 0;
      do {
        lVar7 = lVar29 + 2;
        *(undefined2 *)
         ((long)puVar30 + ((ulong)*(ushort *)((long)&DAT_00a6df80 + uVar12 * 2 + lVar29) + 0x48) * 2
         ) = 0;
        lVar29 = lVar7;
      } while (lVar7 != ((ulong)(0x12 - (uint)uVar12) + 1) * 2);
      puVar30[0x21] = 0x13;
    }
    *(uint **)(puVar30 + 0x22) = puVar30 + 0x154;
    *(uint **)(puVar30 + 0x18) = puVar30 + 0x154;
    puVar30[0x1c] = 7;
    iVar6 = FUN_009bc9b0(0,puVar30 + 0x24,0x13,puVar30 + 0x22,puVar30 + 0x1c,puVar30 + 0xc4);
    if (iVar6 == 0) {
      puVar30[0x21] = 0;
      *puVar30 = 0x12;
      uVar18 = 0;
LAB_009bae60:
      uVar19 = puVar30[0x1f];
      uVar26 = uVar19 + puVar30[0x20];
LAB_009bae78:
      do {
        if (uVar26 <= uVar18) goto LAB_009bbf1c;
        uVar14 = (1 << (ulong)(puVar30[0x1c] & 0x1f)) - 1;
        lVar29 = *(long *)(puVar30 + 0x18) + (ulong)(uVar14 & (uint)uVar31) * 4;
        bVar1 = *(byte *)(lVar29 + 1);
        uVar3 = *(ushort *)(lVar29 + 2);
        pbVar9 = (byte *)(__src);
        if ((uint)uVar28 < (uint)(ulong)bVar1) {
          do {
            __src = (byte *)(pbVar9);
            uVar5 = (uint)uVar28;
            if (uVar27 == 0) goto LAB_009ba5c8;
            __src = (byte *)(pbVar9 + 1);
            uVar27 = uVar27 - 1;
            uVar12 = uVar28 & 0x3f;
            uVar5 = (uint)uVar28 + 8;
            uVar28 = (ulong)uVar5;
            uVar31 = uVar31 + ((ulong)*pbVar9 << uVar12);
            lVar29 = *(long *)(puVar30 + 0x18) + (ulong)(uVar14 & (uint)uVar31) * 4;
            bVar1 = *(byte *)(lVar29 + 1);
            uVar3 = *(ushort *)(lVar29 + 2);
            pbVar9 = (byte *)(__src);
          } while (uVar5 < bVar1);
        }
        uVar12 = (ulong)bVar1;
        uVar14 = (uint)(ulong)bVar1;
        uVar5 = (uint)uVar28;
        if (0xf < uVar3) {
          uVar24 = uVar27;
          if (uVar3 == 0x10) {
            while (uVar5 < uVar14 + 2) {
              uVar27 = 0;
              uVar5 = (uint)uVar28;
              if (uVar24 == 0) goto LAB_009ba5c8;
              uVar24 = uVar24 - 1;
              uVar16 = uVar28 & 0x3f;
              uVar5 = (uint)uVar28 + 8;
              uVar28 = (ulong)uVar5;
              uVar31 = uVar31 + ((ulong)*__src << uVar16);
              __src = (byte *)(__src + 1);
            }
            uVar31 = uVar31 >> (uVar12 & 0x3f);
            uVar28 = (ulong)(uVar5 - uVar14);
            uVar27 = uVar24;
            if (uVar18 != 0) {
              iVar21 = ((uint)uVar31 & 3) + 3;
              uVar31 = uVar31 >> 2;
              uVar28 = (ulong)((uVar5 - uVar14) - 2);
              uVar17 = *(undefined2 *)((long)puVar30 + ((ulong)(uVar18 - 1) + 0x48) * 2);
              goto LAB_009baf38;
            }
          }
          else {
            if (uVar3 == 0x11) {
              while (uVar5 < uVar14 + 3) {
                uVar27 = 0;
                uVar5 = (uint)uVar28;
                if (uVar24 == 0) goto LAB_009ba5c8;
                uVar24 = uVar24 - 1;
                uVar16 = uVar28 & 0x3f;
                uVar5 = (uint)uVar28 + 8;
                uVar28 = (ulong)uVar5;
                uVar31 = uVar31 + ((ulong)*__src << uVar16);
                __src = (byte *)(__src + 1);
              }
              uVar12 = uVar31 >> (uVar12 & 0x3f);
              uVar28 = (ulong)(uVar5 + (-3 - uVar14));
              uVar31 = uVar12 >> 3;
              iVar21 = ((uint)uVar12 & 7) + 3;
              uVar17 = 0;
            }
            else {
              while (uVar5 < uVar14 + 7) {
                uVar27 = 0;
                uVar5 = (uint)uVar28;
                if (uVar24 == 0) goto LAB_009ba5c8;
                uVar24 = uVar24 - 1;
                uVar16 = uVar28 & 0x3f;
                uVar5 = (uint)uVar28 + 8;
                uVar28 = (ulong)uVar5;
                uVar31 = uVar31 + ((ulong)*__src << uVar16);
                __src = (byte *)(__src + 1);
              }
              uVar12 = uVar31 >> (uVar12 & 0x3f);
              uVar28 = (ulong)(uVar5 + (-7 - uVar14));
              uVar31 = uVar12 >> 7;
              iVar21 = ((uint)uVar12 & 0x7f) + 0xb;
              uVar17 = 0;
            }
LAB_009baf38:
            uVar5 = iVar21 + uVar18;
            uVar27 = uVar24;
            if (uVar5 <= uVar26) {
              do {
                uVar12 = (ulong)uVar18;
                uVar18 = uVar18 + 1;
                *(undefined2 *)((long)puVar30 + uVar12 * 2 + 0x90) = uVar17;
              } while (uVar5 != uVar18);
              puVar30[0x21] = uVar18;
              goto LAB_009bae78;
            }
          }
          uVar18 = 0x1d;
          param_1[6] = (long)"invalid bit length repeat";
          *puVar30 = 0x1d;
          goto LAB_009ba130;
        }
        puVar30[0x21] = uVar18 + 1;
        uVar31 = uVar31 >> (uVar12 & 0x3f);
        *(ushort *)((long)puVar30 + (ulong)uVar18 * 2 + 0x90) = uVar3;
        uVar28 = (ulong)(uVar5 - uVar14);
        uVar18 = uVar18 + 1;
      } while( true );
    }
    uVar18 = 0x1d;
    param_1[6] = (long)"invalid code lengths set";
    *puVar30 = 0x1d;
    goto LAB_009ba130;
  case 0x9bae5c:
    uVar18 = puVar30[0x21];
    goto LAB_009bae60;
  case 0x9baf64:
    goto joined_r0x009baf68;
  case 0x9baf70:
    uVar18 = puVar30[0x17];
    if (uVar18 != 0) goto LAB_009ba314;
    goto LAB_009ba36c;
  case 0x9baf7c:
    iVar6 = -3;
    break;
  case 0x9baf84:
    uVar18 = puVar30[0x17];
    uVar26 = uVar27;
    goto joined_r0x009baf88;
  case 0x9baf90:
    if (uVar32 != 0) {
      uVar18 = 0x14;
      *__dest = (char)puVar30[0x15];
      uVar32 = uVar32 - 1;
      *puVar30 = 0x14;
      __dest = (undefined1 *)(__dest + 1);
      goto LAB_009ba130;
    }
    break;
  case 0x9bafb0:
    uVar18 = puVar30[2];
    uVar12 = uVar28;
LAB_009bafb4:
    uVar5 = (uint)uVar12;
    if ((uVar18 == 0) || (puVar30[4] == 0)) {
LAB_009bbdf0:
      iVar6 = 1;
      *puVar30 = 0x1c;
      break;
    }
    uVar28 = uVar12;
    if (uVar5 < 0x20) {
      if (uVar27 == 0) break;
      uVar18 = uVar5 + 8;
      uVar28 = (ulong)uVar18;
      pbVar9 = (byte *)(__src + 1);
      uVar31 = uVar31 + ((ulong)*__src << (uVar12 & 0x3f));
      if (uVar18 < 0x20) {
        if (uVar27 - 1 == 0) {
LAB_009bb9d8:
          uVar27 = 0;
          __src = (byte *)(pbVar9);
          uVar5 = uVar18;
          break;
        }
        uVar26 = uVar5 + 0x10;
        pbVar9 = (byte *)(__src + 2);
        uVar31 = uVar31 + ((ulong)__src[1] << (uVar28 & 0x3f));
        if (uVar26 < 0x20) {
          if (uVar27 - 2 == 0) {
LAB_009bbcac:
            uVar27 = 0;
            __src = (byte *)(pbVar9);
            uVar5 = uVar26;
            break;
          }
          uVar18 = uVar5 + 0x18;
          pbVar9 = (byte *)(__src + 3);
          uVar31 = uVar31 + ((ulong)__src[2] << ((ulong)uVar26 & 0x3f));
          if (uVar18 < 0x20) {
            if (uVar27 - 3 == 0) goto LAB_009bb9d8;
            pbVar9 = (byte *)(__src + 4);
            uVar31 = uVar31 + ((ulong)__src[3] << ((ulong)uVar18 & 0x3f));
            uVar28 = (ulong)(uVar5 + 0x20);
            uVar27 = uVar27 - 4;
          }
          else {
            uVar28 = (ulong)uVar18;
            uVar27 = uVar27 - 3;
          }
        }
        else {
          uVar28 = (ulong)uVar26;
          uVar27 = uVar27 - 2;
        }
      }
      else {
        uVar27 = uVar27 - 1;
      }
      __src = (byte *)(pbVar9);
    }
    if (puVar30[8] == uVar31) {
      uVar5 = 0;
      uVar31 = 0;
      goto LAB_009bbdf0;
    }
    uVar18 = 0x1d;
    param_1[6] = (long)"incorrect length check";
    *puVar30 = 0x1d;
    goto LAB_009ba130;
  case 0x9bb078:
    uVar26 = puVar30[2];
    if (uVar26 == 0) {
      uVar18 = 0xc;
      *puVar30 = 0xc;
    }
    else {
      if (uVar5 < 0x10) {
        if (uVar27 == 0) break;
        uVar18 = uVar5 + 8;
        uVar12 = (ulong)uVar18;
        pbVar9 = (byte *)(__src + 1);
        uVar31 = uVar31 + ((ulong)*__src << (uVar28 & 0x3f));
        if (0xf < uVar18) {
          uVar27 = uVar27 - 1;
LAB_009bb0c8:
          uVar28 = (ulong)uVar18;
          __src = (byte *)(pbVar9);
          goto LAB_009bb0cc;
        }
        if (uVar27 - 1 != 0) {
          pbVar9 = (byte *)(__src + 2);
          uVar18 = uVar5 + 0x10;
          uVar31 = uVar31 + ((ulong)__src[1] << (uVar12 & 0x3f));
          uVar27 = uVar27 - 2;
          goto LAB_009bb0c8;
        }
        goto LAB_009bb1a8;
      }
LAB_009bb0cc:
      if ((uVar31 == 0x8b1f) && ((uVar26 >> 1 & 1) != 0)) {
        uVar28 = 0;
        uVar31 = 0;
        uVar11 = (decltype(uVar11))crc32(0,0,0);
        local_8 = 0x1f;
        *(undefined8 *)(puVar30 + 6) = uVar11;
        local_7 = 0x8b;
        uVar11 = (decltype(uVar11))crc32(uVar11,&local_8,2);
        *(undefined8 *)(puVar30 + 6) = uVar11;
        uVar18 = 1;
        *puVar30 = 1;
      }
      else {
        puVar30[4] = 0;
        if (*(long *)(puVar30 + 10) != 0) {
          *(undefined4 *)(*(long *)(puVar30 + 10) + 0x48) = 0xffffffff;
        }
        if (((uVar26 & 1) != 0) &&
           (uVar12 = (uVar31 & 0xff) * 0x100 + (uVar31 >> 8),
           uVar12 == (uVar12 / 0x1f + (uVar12 - uVar12 / 0x1f >> 1) >> 4) * 0x1f)) {
          if (((uint)uVar31 & 0xf) != 8) {
            uVar18 = 0x1d;
            param_1[6] = (long)"unknown compression method";
            *puVar30 = 0x1d;
            goto LAB_009ba130;
          }
          uVar31 = uVar31 >> 4;
          uVar18 = ((uint)uVar31 & 0xf) + 8;
          if (puVar30[0xc] == 0) {
            puVar30[0xc] = uVar18;
          }
          else if (puVar30[0xc] < uVar18) {
            uVar18 = 0x1d;
            param_1[6] = (long)"invalid window size";
            uVar28 = (ulong)((int)uVar28 - 4);
            *puVar30 = 0x1d;
            goto LAB_009ba130;
          }
          puVar30[5] = 1 << (ulong)uVar18;
          uVar12 = uVar31 & 0x200;
          uVar28 = 0;
          lVar29 = (decltype(lVar29))adler32(0,0,0);
          *(long *)(puVar30 + 6) = lVar29;
          param_1[0xc] = lVar29;
          uVar31 = 0;
          uVar18 = 9;
          if (uVar12 == 0) {
            uVar18 = 0xb;
          }
          *puVar30 = uVar18;
          goto LAB_009b9fac;
        }
        uVar18 = 0x1d;
        param_1[6] = (long)"incorrect header check";
        *puVar30 = 0x1d;
      }
    }
    goto LAB_009ba130;
  }
  goto LAB_009ba5c8;
LAB_009bbf1c:
  if ((short)puVar30[0xa4] == 0) {
    uVar18 = 0x1d;
    param_1[6] = (long)"invalid code -- missing end-of-block";
    *puVar30 = 0x1d;
    goto LAB_009ba130;
  }
  *(uint **)(puVar30 + 0x22) = puVar30 + 0x154;
  *(uint **)(puVar30 + 0x18) = puVar30 + 0x154;
  puVar30[0x1c] = 9;
  iVar6 = FUN_009bc9b0(1,puVar30 + 0x24,uVar19,puVar30 + 0x22,puVar30 + 0x1c,puVar30 + 0xc4);
  if (iVar6 != 0) {
    uVar18 = 0x1d;
    param_1[6] = (long)"invalid literal/lengths set";
    *puVar30 = 0x1d;
    goto LAB_009ba130;
  }
  *(undefined8 *)(puVar30 + 0x1a) = *(undefined8 *)(puVar30 + 0x22);
  puVar30[0x1d] = 6;
  iVar6 = FUN_009bc9b0(2,(long)puVar30 + ((ulong)puVar30[0x1f] + 0x48) * 2,puVar30[0x20],
                       puVar30 + 0x22,puVar30 + 0x1d,puVar30 + 0xc4);
  if (iVar6 != 0) {
    uVar18 = 0x1d;
    param_1[6] = (long)"invalid distances set";
    *puVar30 = 0x1d;
    goto LAB_009ba130;
  }
  *puVar30 = 0x13;
  uVar5 = (uint)uVar28;
  if (param_2 != 6) {
switchD_009ba13c_caseD_9ba3dc:
    *puVar30 = 0x14;
switchD_009ba13c_caseD_9ba3e4:
    if ((5 < uVar27) && (0x101 < uVar32)) {
      param_1[3] = (long)__dest;
      *(uint *)(param_1 + 4) = uVar32;
      *param_1 = (long)__src;
      *(uint *)(param_1 + 1) = uVar27;
      *(ulong *)(puVar30 + 0x12) = uVar31;
      puVar30[0x14] = (uint)uVar28;
      FUN_009c2608(param_1,uVar22);
      uVar18 = *puVar30;
      __dest = (undefined1 *)param_1[3];
      uVar32 = *(uint *)(param_1 + 4);
      __src = (byte *)*param_1;
      uVar27 = *(uint *)(param_1 + 1);
      uVar31 = *(ulong *)(puVar30 + 0x12);
      uVar28 = (ulong)puVar30[0x14];
      if (uVar18 != 0xb) goto LAB_009b9fac;
LAB_009bb5d8:
      puVar30[0x6f9] = 0xffffffff;
      goto LAB_009ba130;
    }
    lVar15 = *(long *)(puVar30 + 0x18);
    puVar30[0x6f9] = 0;
    uVar18 = (1 << (ulong)(puVar30[0x1c] & 0x1f)) - 1;
    lVar7 = (ulong)(uVar18 & (uint)uVar31) * 4;
    lVar29 = lVar15 + lVar7;
    bVar2 = *(byte *)(lVar15 + lVar7);
    bVar1 = *(byte *)(lVar29 + 1);
    uVar3 = *(ushort *)(lVar29 + 2);
    pbVar9 = (byte *)(__src);
    uVar26 = uVar27;
    if ((uint)uVar28 < (uint)(ulong)bVar1) {
      do {
        uVar27 = 0;
        __src = (byte *)(pbVar9);
        uVar5 = (uint)uVar28;
        if (uVar26 == 0) goto LAB_009ba5c8;
        __src = (byte *)(pbVar9 + 1);
        uVar26 = uVar26 - 1;
        uVar12 = uVar28 & 0x3f;
        uVar27 = (uint)uVar28 + 8;
        uVar28 = (ulong)uVar27;
        uVar31 = uVar31 + ((ulong)*pbVar9 << uVar12);
        lVar7 = (ulong)(uVar18 & (uint)uVar31) * 4;
        lVar29 = lVar15 + lVar7;
        bVar2 = *(byte *)(lVar15 + lVar7);
        bVar1 = *(byte *)(lVar29 + 1);
        uVar3 = *(ushort *)(lVar29 + 2);
        pbVar9 = (byte *)(__src);
      } while (uVar27 < bVar1);
    }
    uVar18 = (uint)bVar2;
    uVar12 = (ulong)bVar1;
    uVar19 = (uint)uVar3;
    uVar5 = (uint)uVar28;
    uVar27 = uVar26;
    if (uVar18 == 0) {
      uVar31 = uVar31 >> (uVar12 & 0x3f);
      uVar28 = (ulong)(uVar5 - bVar1);
      puVar30[0x6f9] = (uint)(ulong)bVar1;
      puVar30[0x15] = uVar19;
LAB_009ba480:
      uVar18 = 0x19;
      *puVar30 = 0x19;
      goto LAB_009ba130;
    }
    uVar14 = (uint)(ulong)bVar1;
    if ((bVar2 & 0xf0) == 0) {
      uVar18 = (1 << (ulong)(uVar14 + uVar18 & 0x1f)) - 1;
      lVar7 = (ulong)(((uVar18 & (uint)uVar31) >> (ulong)(uVar14 & 0x1f)) + uVar19) * 4;
      lVar29 = lVar15 + lVar7;
      bVar2 = *(byte *)(lVar15 + lVar7);
      bVar1 = *(byte *)(lVar29 + 1);
      uVar3 = *(ushort *)(lVar29 + 2);
      uVar27 = uVar14 + bVar1;
      pbVar9 = (byte *)(__src);
      if (uVar5 < uVar27) {
        do {
          uVar27 = 0;
          __src = (byte *)(pbVar9);
          uVar5 = (uint)uVar28;
          if (uVar26 == 0) goto LAB_009ba5c8;
          __src = (byte *)(pbVar9 + 1);
          uVar26 = uVar26 - 1;
          uVar16 = uVar28 & 0x3f;
          uVar5 = (uint)uVar28 + 8;
          uVar28 = (ulong)uVar5;
          uVar31 = uVar31 + ((ulong)*pbVar9 << uVar16);
          lVar7 = (ulong)(((uVar18 & (uint)uVar31) >> (ulong)(uVar14 & 0x1f)) + uVar19) * 4;
          lVar29 = lVar15 + lVar7;
          bVar2 = *(byte *)(lVar15 + lVar7);
          bVar1 = *(byte *)(lVar29 + 1);
          uVar3 = *(ushort *)(lVar29 + 2);
          uVar27 = bVar1 + uVar14;
          pbVar9 = (byte *)(__src);
        } while (uVar5 < uVar27);
      }
      uVar18 = (uint)bVar2;
      puVar30[0x6f9] = uVar27;
      puVar30[0x15] = (uint)uVar3;
      uVar31 = (uVar31 >> (uVar12 & 0x3f)) >> ((ulong)bVar1 & 0x3f);
      uVar28 = (ulong)((uVar5 - uVar14) - (uint)(ulong)bVar1);
      uVar27 = uVar26;
      if (uVar18 == 0) goto LAB_009ba480;
    }
    else {
      uVar31 = uVar31 >> (uVar12 & 0x3f);
      uVar28 = (ulong)(uVar5 - uVar14);
      puVar30[0x6f9] = uVar14;
      puVar30[0x15] = uVar19;
    }
    if ((uVar18 >> 5 & 1) != 0) {
      uVar18 = 0xb;
      *puVar30 = 0xb;
      goto LAB_009bb5d8;
    }
    if ((uVar18 >> 6 & 1) != 0) {
      uVar18 = 0x1d;
      param_1[6] = (long)"invalid literal/length code";
      *puVar30 = 0x1d;
      goto LAB_009ba130;
    }
    uVar18 = uVar18 & 0xf;
    puVar30[0x17] = uVar18;
    *puVar30 = 0x15;
    uVar26 = uVar27;
joined_r0x009baf88:
    if (uVar18 == 0) {
      uVar5 = puVar30[0x15];
      uVar27 = uVar26;
    }
    else {
      uVar27 = (uint)uVar28;
      while (uVar27 < uVar18) {
        uVar27 = 0;
        uVar5 = (uint)uVar28;
        if (uVar26 == 0) goto LAB_009ba5c8;
        uVar26 = uVar26 - 1;
        uVar12 = uVar28 & 0x3f;
        uVar27 = (uint)uVar28 + 8;
        uVar28 = (ulong)uVar27;
        uVar31 = uVar31 + ((ulong)*__src << uVar12);
        __src = (byte *)(__src + 1);
      }
      uVar28 = (ulong)(uVar27 - uVar18);
      uVar5 = ((1 << (ulong)(uVar18 & 0x1f)) - 1U & (uint)uVar31) + puVar30[0x15];
      uVar31 = uVar31 >> ((ulong)uVar18 & 0x3f);
      puVar30[0x15] = uVar5;
      puVar30[0x6f9] = puVar30[0x6f9] + uVar18;
      uVar27 = uVar26;
    }
    puVar30[0x6fa] = uVar5;
    *puVar30 = 0x16;
switchD_009ba13c_caseD_9ba4b0:
    lVar15 = *(long *)(puVar30 + 0x1a);
    uVar18 = (1 << (ulong)(puVar30[0x1d] & 0x1f)) - 1;
    lVar7 = (ulong)(uVar18 & (uint)uVar31) * 4;
    lVar29 = lVar15 + lVar7;
    bVar2 = *(byte *)(lVar15 + lVar7);
    bVar1 = *(byte *)(lVar29 + 1);
    uVar3 = *(ushort *)(lVar29 + 2);
    uVar5 = (uint)(ulong)bVar1;
    pbVar9 = (byte *)(__src);
    uVar26 = uVar27;
    if ((uint)uVar28 < uVar5) {
      do {
        uVar27 = 0;
        __src = (byte *)(pbVar9);
        uVar5 = (uint)uVar28;
        if (uVar26 == 0) goto LAB_009ba5c8;
        __src = (byte *)(pbVar9 + 1);
        uVar26 = uVar26 - 1;
        uVar12 = uVar28 & 0x3f;
        uVar27 = (uint)uVar28 + 8;
        uVar28 = (ulong)uVar27;
        uVar31 = uVar31 + ((ulong)*pbVar9 << uVar12);
        lVar7 = (ulong)(uVar18 & (uint)uVar31) * 4;
        lVar29 = lVar15 + lVar7;
        bVar2 = *(byte *)(lVar15 + lVar7);
        bVar1 = *(byte *)(lVar29 + 1);
        uVar3 = *(ushort *)(lVar29 + 2);
        uVar5 = (uint)(ulong)bVar1;
        pbVar9 = (byte *)(__src);
      } while (uVar27 < bVar1);
    }
    uVar18 = (uint)uVar28;
    if ((bVar2 & 0xf0) == 0) {
      uVar19 = (uint)(ulong)bVar1;
      uVar24 = (uint)uVar3;
      uVar14 = (1 << (ulong)(uVar19 + bVar2 & 0x1f)) - 1;
      lVar7 = (ulong)(((uVar14 & (uint)uVar31) >> (ulong)(uVar19 & 0x1f)) + uVar24) * 4;
      lVar29 = lVar15 + lVar7;
      bVar2 = *(byte *)(lVar15 + lVar7);
      uVar5 = (uint)*(byte *)(lVar29 + 1);
      uVar3 = *(ushort *)(lVar29 + 2);
      pbVar9 = (byte *)(__src);
      if (uVar18 < uVar19 + uVar5) {
        do {
          uVar27 = 0;
          __src = (byte *)(pbVar9);
          uVar5 = (uint)uVar28;
          if (uVar26 == 0) goto LAB_009ba5c8;
          __src = (byte *)(pbVar9 + 1);
          uVar26 = uVar26 - 1;
          uVar12 = uVar28 & 0x3f;
          uVar18 = (uint)uVar28 + 8;
          uVar28 = (ulong)uVar18;
          uVar31 = uVar31 + ((ulong)*pbVar9 << uVar12);
          lVar7 = (ulong)(((uVar14 & (uint)uVar31) >> (ulong)(uVar19 & 0x1f)) + uVar24) * 4;
          lVar29 = lVar15 + lVar7;
          bVar2 = *(byte *)(lVar15 + lVar7);
          uVar5 = (uint)*(byte *)(lVar29 + 1);
          uVar3 = *(ushort *)(lVar29 + 2);
          pbVar9 = (byte *)(__src);
        } while (uVar18 < uVar5 + uVar19);
      }
      uVar28 = (ulong)uVar5;
      uVar31 = uVar31 >> ((ulong)bVar1 & 0x3f);
      uVar18 = uVar18 - uVar19;
      uVar19 = uVar19 + puVar30[0x6f9];
      uVar27 = uVar26;
    }
    else {
      uVar19 = puVar30[0x6f9];
      uVar28 = (ulong)bVar1;
      uVar27 = uVar26;
    }
    puVar30[0x6f9] = uVar19 + (int)uVar28;
    uVar31 = uVar31 >> (uVar28 & 0x3f);
    uVar28 = (ulong)(uVar18 - uVar5);
    if ((bVar2 >> 6 & 1) != 0) {
      uVar18 = 0x1d;
      param_1[6] = (long)"invalid distance code";
      *puVar30 = 0x1d;
      goto LAB_009ba130;
    }
    uVar18 = bVar2 & 0xf;
    puVar30[0x16] = (uint)uVar3;
    puVar30[0x17] = uVar18;
    *puVar30 = 0x17;
    if ((bVar2 & 0xf) != 0) {
LAB_009ba314:
      uVar5 = (uint)uVar28;
      uVar26 = uVar27;
      while (uVar5 < uVar18) {
        uVar27 = 0;
        uVar5 = (uint)uVar28;
        if (uVar26 == 0) goto LAB_009ba5c8;
        uVar26 = uVar26 - 1;
        uVar12 = uVar28 & 0x3f;
        uVar5 = (uint)uVar28 + 8;
        uVar28 = (ulong)uVar5;
        uVar31 = uVar31 + ((ulong)*__src << uVar12);
        __src = (byte *)(__src + 1);
      }
      uVar28 = (ulong)(uVar5 - uVar18);
      uVar27 = (uint)uVar31;
      uVar31 = uVar31 >> ((ulong)uVar18 & 0x3f);
      puVar30[0x16] = puVar30[0x16] + ((1 << (ulong)(uVar18 & 0x1f)) - 1U & uVar27);
      puVar30[0x6f9] = puVar30[0x6f9] + uVar18;
      uVar27 = uVar26;
    }
LAB_009ba36c:
    *puVar30 = 0x18;
switchD_009ba13c_caseD_9ba374:
    uVar5 = (uint)uVar28;
    if (uVar32 != 0) {
      uVar18 = puVar30[0x16];
      if (uVar22 - uVar32 < uVar18) {
        uVar18 = uVar18 - (uVar22 - uVar32);
        if ((puVar30[0xe] < uVar18) && (puVar30[0x6f8] != 0)) {
          uVar18 = 0x1d;
          param_1[6] = (long)"invalid distance too far back";
          *puVar30 = 0x1d;
          goto LAB_009ba130;
        }
        uVar5 = puVar30[0xf];
        if (uVar5 < uVar18) {
          uVar18 = uVar18 - uVar5;
          puVar13 = (undefined1 *)(*(long *)(puVar30 + 0x10) + (ulong)(puVar30[0xd] - uVar18));
        }
        else {
          puVar13 = (undefined1 *)(*(long *)(puVar30 + 0x10) + (ulong)(uVar5 - uVar18));
        }
        uVar5 = puVar30[0x15];
        if (uVar5 < uVar18) {
          uVar18 = uVar5;
        }
      }
      else {
        uVar5 = puVar30[0x15];
        puVar13 = (undefined1 *)(__dest + -(ulong)uVar18);
        uVar18 = uVar5;
      }
      if (uVar32 < uVar18) {
        uVar18 = uVar32;
      }
      puVar30[0x15] = uVar5 - uVar18;
      uVar32 = uVar32 - uVar18;
      if ((__dest < puVar13 + 0x10 && (void *)puVar13 < __dest + 0x10) || (uVar18 < 0x16)) {
        uVar12 = (ulong)(uVar18 - 1);
        lVar29 = 0;
        do {
          __dest[lVar29] = puVar13[lVar29];
          lVar29 = lVar29 + 1;
        } while (lVar29 != uVar12 + 1);
      }
      else {
        uVar5 = -(int)(intptr_t)puVar13 & 0xf;
        if (uVar18 < uVar5) {
          uVar5 = uVar18;
        }
        if (uVar5 == 0) {
          uVar12 = (ulong)(uVar18 - 1);
          puVar20 = (undefined1 *)(__dest);
          puVar23 = (undefined1 *)(puVar13);
          uVar26 = uVar18;
        }
        else {
          *__dest = *puVar13;
          uVar12 = (ulong)(uVar18 - 1);
          puVar20 = (undefined1 *)(__dest + 1);
          puVar23 = (undefined1 *)(puVar13 + 1);
          uVar26 = uVar18 - 1;
          if (uVar5 != 1) {
            __dest[1] = puVar13[1];
            puVar20 = (undefined1 *)(__dest + 2);
            puVar23 = (undefined1 *)(puVar13 + 2);
            uVar26 = uVar18 - 2;
            if (uVar5 != 2) {
              __dest[2] = puVar13[2];
              puVar20 = (undefined1 *)(__dest + 3);
              puVar23 = (undefined1 *)(puVar13 + 3);
              uVar26 = uVar18 - 3;
              if (uVar5 != 3) {
                __dest[3] = puVar13[3];
                puVar20 = (undefined1 *)(__dest + 4);
                puVar23 = (undefined1 *)(puVar13 + 4);
                uVar26 = uVar18 - 4;
                if (uVar5 != 4) {
                  __dest[4] = puVar13[4];
                  puVar20 = (undefined1 *)(__dest + 5);
                  puVar23 = (undefined1 *)(puVar13 + 5);
                  uVar26 = uVar18 - 5;
                  if (uVar5 != 5) {
                    __dest[5] = puVar13[5];
                    puVar20 = (undefined1 *)(__dest + 6);
                    puVar23 = (undefined1 *)(puVar13 + 6);
                    uVar26 = uVar18 - 6;
                    if (uVar5 != 6) {
                      __dest[6] = puVar13[6];
                      puVar20 = (undefined1 *)(__dest + 7);
                      puVar23 = (undefined1 *)(puVar13 + 7);
                      uVar26 = uVar18 - 7;
                      if (uVar5 != 7) {
                        __dest[7] = puVar13[7];
                        puVar20 = (undefined1 *)(__dest + 8);
                        puVar23 = (undefined1 *)(puVar13 + 8);
                        uVar26 = uVar18 - 8;
                        if (uVar5 != 8) {
                          __dest[8] = puVar13[8];
                          puVar20 = (undefined1 *)(__dest + 9);
                          puVar23 = (undefined1 *)(puVar13 + 9);
                          uVar26 = uVar18 - 9;
                          if (uVar5 != 9) {
                            __dest[9] = puVar13[9];
                            puVar20 = (undefined1 *)(__dest + 10);
                            puVar23 = (undefined1 *)(puVar13 + 10);
                            uVar26 = uVar18 - 10;
                            if (uVar5 != 10) {
                              __dest[10] = puVar13[10];
                              puVar20 = (undefined1 *)(__dest + 0xb);
                              puVar23 = (undefined1 *)(puVar13 + 0xb);
                              uVar26 = uVar18 - 0xb;
                              if (uVar5 != 0xb) {
                                __dest[0xb] = puVar13[0xb];
                                puVar20 = (undefined1 *)(__dest + 0xc);
                                puVar23 = (undefined1 *)(puVar13 + 0xc);
                                uVar26 = uVar18 - 0xc;
                                if (uVar5 != 0xc) {
                                  __dest[0xc] = puVar13[0xc];
                                  puVar20 = (undefined1 *)(__dest + 0xd);
                                  puVar23 = (undefined1 *)(puVar13 + 0xd);
                                  uVar26 = uVar18 - 0xd;
                                  if (uVar5 != 0xd) {
                                    __dest[0xd] = puVar13[0xd];
                                    puVar20 = (undefined1 *)(__dest + 0xe);
                                    puVar23 = (undefined1 *)(puVar13 + 0xe);
                                    uVar26 = uVar18 - 0xe;
                                    if (uVar5 == 0xf) {
                                      __dest[0xe] = puVar13[0xe];
                                      puVar20 = (undefined1 *)(__dest + 0xf);
                                      puVar23 = (undefined1 *)(puVar13 + 0xf);
                                      uVar26 = uVar18 - 0xf;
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
        uVar19 = ((uVar18 - uVar5) - 0x10 >> 4) + 1;
        uVar14 = uVar19 * 0x10;
        if (0xe < (int)uVar12 - uVar5) {
          uVar24 = 0;
          puVar10 = (undefined8 *)(puVar13 + uVar5);
          puVar25 = (undefined8 *)(__dest + uVar5);
          do {
            uVar11 = *puVar10;
            uVar24 = uVar24 + 1;
            puVar25[1] = (undefined8)(puVar10[1]);
            *puVar25 = (undefined8)(uVar11);
            puVar10 = (undefined8 *)(puVar10 + 2);
            puVar25 = (undefined8 *)(puVar25 + 2);
          } while (uVar24 < uVar19);
          puVar20 = (undefined1 *)(puVar20 + uVar14);
          uVar26 = uVar26 + uVar19 * -0x10;
          puVar23 = (undefined1 *)(puVar23 + uVar14);
          if (uVar14 == uVar18 - uVar5) goto LAB_009bb53c;
        }
        *puVar20 = *puVar23;
        if (((((((uVar26 != 1) && (puVar20[1] = puVar23[1], uVar26 != 2)) &&
               (puVar20[2] = puVar23[2], uVar26 != 3)) &&
              ((puVar20[3] = puVar23[3], uVar26 != 4 && (puVar20[4] = puVar23[4], uVar26 != 5)))) &&
             (puVar20[5] = puVar23[5], uVar26 != 6)) &&
            (((puVar20[6] = puVar23[6], uVar26 != 7 && (puVar20[7] = puVar23[7], uVar26 != 8)) &&
             ((puVar20[8] = puVar23[8], uVar26 != 9 &&
              (((puVar20[9] = puVar23[9], uVar26 != 10 && (puVar20[10] = puVar23[10], uVar26 != 0xb)
                ) && (puVar20[0xb] = puVar23[0xb], uVar26 != 0xc)))))))) &&
           ((puVar20[0xc] = puVar23[0xc], uVar26 != 0xd &&
            (puVar20[0xd] = puVar23[0xd], uVar26 != 0xe)))) {
          puVar20[0xe] = puVar23[0xe];
        }
      }
LAB_009bb53c:
      __dest = (undefined1 *)(__dest + uVar12 + 1);
      if (puVar30[0x15] == 0) {
        uVar18 = 0x14;
        *puVar30 = 0x14;
        goto LAB_009ba130;
      }
      uVar18 = *puVar30;
      goto LAB_009b9fac;
    }
  }
LAB_009ba5c8:
  param_1[3] = (long)__dest;
  *(uint *)(param_1 + 4) = uVar32;
  *param_1 = (long)__src;
  *(uint *)(param_1 + 1) = uVar27;
  *(ulong *)(puVar30 + 0x12) = uVar31;
  puVar30[0x14] = uVar5;
  if ((puVar30[0xd] != 0) ||
     (((uVar22 != uVar32 && (*puVar30 < 0x1d)) && ((param_2 != 4 || (*puVar30 < 0x1a)))))) {
    lVar29 = param_1[7];
    uVar32 = uVar22 - uVar32;
    pvVar8 = *(void **)(lVar29 + 0x40);
    if (pvVar8 == (void *)0x0) {
      pvVar8 = (void *)lift_fcall((unsigned long)(param_1[8]), param_1[10],1 << (ulong)(*(uint *)(lVar29 + 0x30) & 0x1f),1);
      *(void **)(lVar29 + 0x40) = pvVar8;
      if (pvVar8 == (void *)0x0) {
        *puVar30 = 0x1e;
        return -4;
      }
    }
    uVar18 = *(uint *)(lVar29 + 0x34);
    if (uVar18 == 0) {
      *(undefined4 *)(lVar29 + 0x3c) = 0;
      uVar18 = 1 << (ulong)(*(uint *)(lVar29 + 0x30) & 0x1f);
      *(undefined4 *)(lVar29 + 0x38) = 0;
      *(uint *)(lVar29 + 0x34) = uVar18;
    }
    if (uVar32 < uVar18) {
      uVar18 = uVar18 - *(uint *)(lVar29 + 0x3c);
      if (uVar32 < uVar18) {
        uVar18 = uVar32;
      }
      memcpy((void *)((long)pvVar8 + (ulong)*(uint *)(lVar29 + 0x3c)),__dest + -(ulong)uVar32,
             (ulong)uVar18);
      uVar32 = uVar32 - uVar18;
      if (uVar32 == 0) {
        uVar32 = uVar18 + *(int *)(lVar29 + 0x3c);
        *(uint *)(lVar29 + 0x3c) = uVar32;
        if (uVar32 == *(uint *)(lVar29 + 0x34)) {
          *(undefined4 *)(lVar29 + 0x3c) = 0;
        }
        if (*(uint *)(lVar29 + 0x38) < *(uint *)(lVar29 + 0x34)) {
          *(uint *)(lVar29 + 0x38) = uVar18 + *(uint *)(lVar29 + 0x38);
        }
      }
      else {
        memcpy(*(void **)(lVar29 + 0x40),__dest + -(ulong)uVar32,(ulong)uVar32);
        *(uint *)(lVar29 + 0x3c) = uVar32;
        *(undefined4 *)(lVar29 + 0x38) = *(undefined4 *)(lVar29 + 0x34);
      }
    }
    else {
      memcpy(pvVar8,__dest + -(ulong)uVar18,(ulong)uVar18);
      *(undefined4 *)(lVar29 + 0x3c) = 0;
      *(undefined4 *)(lVar29 + 0x38) = *(undefined4 *)(lVar29 + 0x34);
    }
  }
  uVar22 = uVar22 - (int)param_1[4];
  uVar31 = (ulong)uVar22;
  lVar29 = *(long *)(puVar30 + 8);
  uVar33 = uVar33 - (int)param_1[1];
  param_1[5] = param_1[5] + uVar31;
  param_1[2] = param_1[2] + (ulong)uVar33;
  *(ulong *)(puVar30 + 8) = lVar29 + uVar31;
  if ((uVar22 != 0) && (puVar30[2] != 0)) {
    if (puVar30[4] == 0) {
      lVar29 = (decltype(lVar29))adler32(*(undefined8 *)(puVar30 + 6),param_1[3] - uVar31,uVar22);
    }
    else {
      lVar29 = (decltype(lVar29))crc32(*(undefined8 *)(puVar30 + 6),param_1[3] - uVar31,uVar22);
    }
    *(long *)(puVar30 + 6) = lVar29;
    param_1[0xc] = lVar29;
  }
  uVar18 = *puVar30;
  iVar21 = 0x40;
  if (puVar30[1] == 0) {
    iVar21 = 0;
  }
  iVar21 = iVar21 + puVar30[0x14];
  if (uVar18 == 0xb) {
    iVar21 = iVar21 + 0x80;
  }
  else if ((uVar18 == 0xe) || (uVar18 == 0x13)) {
    iVar4 = 0x100;
    goto LAB_009ba758;
  }
  iVar4 = 0;
LAB_009ba758:
  *(int *)(param_1 + 0xb) = iVar4 + iVar21;
  if ((uVar22 != 0 || uVar33 != 0) && (param_2 != 4)) {
    return iVar6;
  }
  if (iVar6 == 0) {
    iVar6 = -5;
  }
  return iVar6;
}

static lift_fn_register lift_reg_lift_c_inflate_8b9f24(0x8b9f24UL, (void *)static_cast<int (*)(long *, int)>(&lift_c_inflate));
