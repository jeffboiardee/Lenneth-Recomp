#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_combine_row @ 0x96bc18

void lift_c_png_combine_row(long param_1,byte *param_2,int param_3) LIFT_C_LABEL("png_combine_row");
void lift_c_png_combine_row(long param_1,byte *param_2,int param_3)

{
  ulong uVar1;
  uint uVar2;
  byte bVar3;
  byte bVar4;
  bool bVar5;
  int iVar6;
  uint uVar7;
  ulong uVar8;
  void *pvVar9;
  ulong uVar10;
  size_t __n;
  uint uVar11;
  long lVar12;
  byte *pbVar13;
  ulong uVar14;
  uint uVar15;
  uint uVar16;
  byte bVar17;
  ulong uVar18;
  byte *pbVar19;
  byte bVar20;
  byte *pbVar21;
  
  uVar2 = *(uint *)(param_1 + 0x230);
  uVar14 = (ulong)uVar2;
  bVar3 = *(byte *)(param_1 + 0x2b7);
  bVar4 = *(byte *)(param_1 + 0x2ad);
  pbVar13 = (byte *)(*(long *)(param_1 + 0x260) + 1);
  if (bVar3 == 0) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"internal row logic error");
  }
  uVar7 = (uint)bVar3;
  if (*(ulong *)(param_1 + 0x288) != 0) {
    if (bVar3 < 8) {
      uVar18 = uVar14 * uVar7 + 7 >> 3;
    }
    else {
      uVar18 = (bVar3 >> 3) * uVar14;
    }
    if (uVar18 != *(ulong *)(param_1 + 0x288)) {
                    /* WARNING: Subroutine does not return */
      png_error(param_1,"internal row size calculation error");
    }
  }
  if (uVar14 == 0) {
                    /* WARNING: Subroutine does not return */
    png_error(param_1,"internal row width error");
  }
  uVar16 = bVar3 * uVar2 & 7;
  if (uVar16 == 0) {
    bVar20 = 0;
    pbVar21 = (byte *)0x0;
    bVar17 = 0;
  }
  else {
    if (uVar7 < 8) {
      uVar18 = uVar14 * (uint)bVar3 + 7 >> 3;
    }
    else {
      uVar18 = (bVar3 >> 3) * uVar14;
    }
    pbVar21 = (byte *)(param_2 + (uVar18 - 1));
    bVar20 = param_2[uVar18 - 1];
    if ((*(uint *)(param_1 + 0x16c) >> 0x10 & 1) == 0) {
      bVar17 = (byte)(0xff >> uVar16);
    }
    else {
      bVar17 = (byte)(0xff << (ulong)uVar16);
    }
  }
  if (((*(char *)(param_1 + 0x2ac) == '\0') || ((*(uint *)(param_1 + 0x16c) >> 1 & 1) == 0)) ||
     (5 < bVar4)) {
LAB_0096bcac:
    if (uVar7 < 8) {
      __n = (ulong)uVar2 * (ulong)uVar7 + 7 >> 3;
    }
    else {
      __n = (bVar3 >> 3) * uVar14;
    }
    memcpy(param_2,pbVar13,__n);
  }
  else {
    uVar15 = (uint)(ulong)bVar4;
    uVar16 = uVar15 & 1;
    if (param_3 != 0) {
      if ((param_3 != 1) || ((bVar4 & 1) == 0)) goto LAB_0096bcac;
      uVar16 = 1;
    }
    uVar16 = uVar16 << (ulong)(3 - (uVar15 + 1 >> 1) & 0x1f) & 7;
    if (uVar14 <= uVar16) {
      return;
    }
    uVar11 = (uint)bVar3;
    if (7 < uVar11) {
      if ((bVar3 & 7) != 0) {
                    /* WARNING: Subroutine does not return */
        png_error(param_1,"invalid user transform pixel depth");
      }
      bVar3 = bVar3 >> 3;
      uVar7 = (uint)bVar3;
      uVar14 = (ulong)(uVar16 * bVar3);
      param_2 = param_2 + uVar14;
      uVar18 = (ulong)(uint)bVar3 * (ulong)uVar2 - uVar14;
      pbVar13 = (byte *)(pbVar13 + uVar14);
      if ((param_3 != 0) && (uVar7 = (uint)bVar3 << (ulong)(6 - uVar15 >> 1 & 0x1f), uVar18 < uVar7)
         ) {
        uVar7 = (uint)uVar18;
      }
      uVar2 = (uint)bVar3 << (ulong)(7 - bVar4 >> 1 & 0x1f);
      uVar14 = (ulong)uVar2;
      if (uVar7 == 2) {
        do {
          *param_2 = *pbVar13;
          param_2[1] = pbVar13[1];
          if (uVar18 <= uVar14) {
            return;
          }
          uVar18 = uVar18 - uVar14;
          pbVar13 = (byte *)(pbVar13 + uVar14);
          param_2 = param_2 + uVar14;
        } while (1 < uVar18);
        *param_2 = *pbVar13;
        return;
      }
      if (uVar7 == 3) {
        *param_2 = *pbVar13;
        param_2[1] = pbVar13[1];
        param_2[2] = pbVar13[2];
        if (uVar18 <= uVar14) {
          return;
        }
        uVar18 = uVar18 - uVar14;
        do {
          pbVar13 = (byte *)(pbVar13 + uVar14);
          param_2 = param_2 + uVar14;
          *param_2 = *pbVar13;
          param_2[1] = pbVar13[1];
          param_2[2] = pbVar13[2];
          bVar5 = uVar14 < uVar18;
          uVar18 = uVar18 - uVar14;
        } while (bVar5);
        return;
      }
      if (uVar7 == 1) {
        *param_2 = *pbVar13;
        if (uVar18 <= uVar14) {
          return;
        }
        lVar12 = 0;
        uVar18 = uVar18 - uVar14;
        do {
          param_2[lVar12 + uVar14] = pbVar13[lVar12 + uVar14];
          lVar12 = lVar12 + uVar14;
          bVar5 = uVar14 < uVar18;
          uVar18 = uVar18 - uVar14;
        } while (bVar5);
        return;
      }
      if (((0xf < uVar7) || ((((ulong)pbVar13 | (ulong)param_2) & 1) != 0)) ||
         (((uVar7 | uVar2) & 1) != 0)) {
        uVar10 = uVar18 - uVar14;
        uVar8 = (ulong)uVar7;
        while (pvVar9 = memcpy(param_2,pbVar13,uVar8), uVar14 < uVar18) {
          uVar18 = uVar18 - uVar14;
          pbVar13 = (byte *)(pbVar13 + uVar14);
          param_2 = (byte *)((long)pvVar9 + uVar14);
          uVar1 = uVar10 & 0xffffffff;
          if (uVar8 <= uVar18) {
            uVar1 = uVar8;
          }
          uVar10 = uVar10 - uVar14;
          uVar8 = uVar1;
        }
        return;
      }
      if (((((ulong)pbVar13 | (ulong)param_2) & 3) == 0) && (((uVar7 | uVar2) & 3) == 0)) {
        uVar8 = (ulong)(uVar2 - uVar7) & 0xfffffffc;
        while( true ) {
          uVar10 = (ulong)uVar7;
          do {
            pbVar19 = (byte *)(pbVar13 + 4);
            uVar10 = uVar10 - 4;
            pbVar21 = (byte *)(param_2 + 4);
            *(undefined4 *)param_2 = *(undefined4 *)pbVar13;
            param_2 = pbVar21;
            pbVar13 = (byte *)(pbVar19);
          } while (uVar10 != 0);
          if (uVar18 <= uVar14) break;
          uVar18 = uVar18 - uVar14;
          param_2 = pbVar21 + uVar8;
          pbVar13 = (byte *)(pbVar19 + uVar8);
          if (uVar18 < uVar7) {
            uVar14 = 0;
            do {
              param_2[uVar14] = pbVar13[uVar14];
              uVar14 = uVar14 + 1;
            } while (uVar14 != uVar18);
            return;
          }
        }
        return;
      }
      uVar8 = (ulong)(uVar2 - uVar7) & 0xfffffffe;
      while( true ) {
        uVar10 = (ulong)uVar7;
        do {
          pbVar19 = (byte *)(pbVar13 + 2);
          uVar10 = uVar10 - 2;
          pbVar21 = (byte *)(param_2 + 2);
          *(undefined2 *)param_2 = *(undefined2 *)pbVar13;
          param_2 = pbVar21;
          pbVar13 = (byte *)(pbVar19);
        } while (uVar10 != 0);
        if (uVar18 <= uVar14) break;
        uVar18 = uVar18 - uVar14;
        param_2 = pbVar21 + uVar8;
        pbVar13 = (byte *)(pbVar19 + uVar8);
        if (uVar18 < uVar7) {
          uVar14 = 0;
          do {
            param_2[uVar14] = pbVar13[uVar14];
            uVar14 = uVar14 + 1;
          } while (uVar14 != uVar18);
          return;
        }
      }
      return;
    }
    bVar5 = uVar7 == 1;
    uVar2 = 0;
    if (uVar7 != 0) {
      uVar2 = 8 / uVar11;
    }
    if ((*(uint *)(param_1 + 0x16c) >> 0x10 & 1) == 0) {
      if (param_3 == 0) {
        if (bVar5) {
          iVar6 = 0;
        }
        else {
          iVar6 = 2;
          if (uVar11 == 2) {
            iVar6 = 1;
          }
        }
        uVar7 = *(uint *)(&DAT_00a66f08 + ((long)iVar6 * 6 + (ulong)bVar4) * 4);
      }
      else {
        if (bVar5) {
          iVar6 = 0;
        }
        else {
          iVar6 = 2;
          if (uVar11 == 2) {
            iVar6 = 1;
          }
        }
        uVar7 = *(uint *)(&DAT_00a66e70 + ((long)iVar6 * 3 + (ulong)(bVar4 >> 1) + 9) * 4);
      }
    }
    else if (param_3 == 0) {
      if (bVar5) {
        iVar6 = 0;
      }
      else {
        iVar6 = 2;
        if (uVar11 == 2) {
          iVar6 = 1;
        }
      }
      uVar7 = *(uint *)(&DAT_00a66ec0 + ((long)iVar6 * 6 + (ulong)bVar4) * 4);
    }
    else {
      if (bVar5) {
        iVar6 = 0;
      }
      else {
        iVar6 = 2;
        if (uVar7 == 2) {
          iVar6 = 1;
        }
      }
      uVar7 = *(uint *)(&DAT_00a66e70 + ((long)iVar6 * 3 + (ulong)(bVar4 >> 1)) * 4);
    }
    while( true ) {
      if ((uVar7 & 0xff) != 0) {
        if ((uVar7 & 0xff) == 0xff) {
          *param_2 = *pbVar13;
        }
        else {
          *param_2 = *param_2 & ((byte)uVar7 ^ 0xff) | (byte)uVar7 & *pbVar13;
        }
      }
      if (uVar14 <= uVar2) break;
      uVar14 = uVar14 - uVar2;
      param_2 = param_2 + 1;
      pbVar13 = (byte *)(pbVar13 + 1);
      uVar7 = uVar7 >> 8 | uVar7 << 0x18;
    }
  }
  if (pbVar21 != (byte *)0x0) {
    *pbVar21 = *pbVar21 & (bVar17 ^ 0xff) | bVar17 & bVar20;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_combine_row_86bc18(0x86bc18UL, (void *)static_cast<void (*)(long, byte *, int)>(&lift_c_png_combine_row));
