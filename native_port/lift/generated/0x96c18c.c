#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_read_interlace @ 0x96c18c

void lift_c_png_do_read_interlace(uint *param_1,long param_2,int param_3,uint param_4) LIFT_C_LABEL("png_do_read_interlace");
void lift_c_png_do_read_interlace(uint *param_1,long param_2,int param_3,uint param_4)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  byte *pbVar4;
  bool bVar5;
  uint uVar6;
  byte *pbVar7;
  ulong uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  void *__dest;
  int iVar15;
  uint uVar16;
  ulong __n;
  long lVar17;
  byte *pbVar18;
  void *__src;
  void *pvVar19;
  undefined1 auStack_10 [8];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if ((param_2 == 0) || (param_1 == (uint *)0x0)) goto LAB_0096c2b8;
  uVar16 = *param_1;
  bVar2 = *(byte *)((long)param_1 + 0x13);
  uVar8 = (ulong)bVar2;
  iVar1 = *(int *)(&DAT_00a66f50 + (long)param_3 * 4);
  uVar3 = iVar1 * uVar16;
  if (bVar2 == 2) {
    pbVar18 = (byte *)(param_2 + (ulong)(uVar16 - 1 >> 2));
    pbVar7 = (byte *)(param_2 + (ulong)(uVar3 - 1 >> 2));
    if ((param_4 >> 0x10 & 1) == 0) {
      uVar6 = (~(uVar16 + 3) & 3) << 1;
      uVar10 = 6;
      uVar11 = 0;
      uVar12 = (~(uVar3 + 3) & 3) << 1;
      iVar15 = 2;
    }
    else {
      uVar6 = (uVar16 + 3) * 2 & 6;
      iVar15 = -2;
      uVar10 = 0;
      uVar11 = 6;
      uVar12 = (uVar3 + 3) * 2 & 6;
    }
    if (uVar16 != 0) {
      uVar13 = 0;
      do {
        bVar2 = *pbVar18;
        if (0 < iVar1) {
          iVar9 = 0;
          do {
            bVar5 = uVar10 != uVar12;
            *pbVar7 = (byte)(0x3f3f >> (6 - uVar12 & 0x1f)) & *pbVar7 |
                      (byte)(((int)(uint)(ulong)bVar2 >> (uVar6 & 0x1f) & 3U) << (ulong)(uVar12 & 0x1f));
            iVar9 = iVar9 + 1;
            uVar16 = uVar12 + iVar15;
            uVar12 = uVar11;
            pbVar4 = (byte *)(pbVar7 + -1);
            if (bVar5) {
              uVar12 = uVar16;
              pbVar4 = (byte *)(pbVar7);
            }
            pbVar7 = (byte *)(pbVar4);
          } while (iVar9 != iVar1);
          uVar16 = *param_1;
        }
        if (uVar6 == uVar10) {
          pbVar18 = (byte *)(pbVar18 + -1);
          uVar6 = uVar11;
        }
        else {
          uVar6 = uVar6 + iVar15;
        }
        uVar13 = uVar13 + 1;
      } while (uVar13 < uVar16);
      uVar8 = (ulong)*(byte *)((long)param_1 + 0x13);
      goto LAB_0096c29c;
    }
LAB_0096c2ec:
    *param_1 = uVar3;
  }
  else {
    if (bVar2 == 4) {
      pbVar18 = (byte *)(param_2 + (ulong)(uVar16 - 1 >> 1));
      pbVar7 = (byte *)(param_2 + (ulong)(uVar3 - 1 >> 1));
      if ((param_4 >> 0x10 & 1) == 0) {
        uVar12 = 4;
        if ((uVar16 + 1 & 1) != 0) {
          uVar12 = 0;
        }
        uVar10 = 0;
        uVar6 = 4;
        uVar11 = uVar6;
        if ((uVar3 & 1) == 0) {
          uVar13 = 0;
        }
        else {
          uVar13 = 4;
        }
      }
      else {
        uVar12 = (uVar16 + 1) * 4 & 4;
        uVar6 = 0;
        uVar13 = (uVar3 + 1) * 4 & 4;
        uVar10 = 4;
        uVar11 = 0xfffffffc;
      }
      if (uVar16 == 0) goto LAB_0096c2ec;
      uVar14 = 0;
      do {
        bVar2 = *pbVar18;
        if (0 < iVar1) {
          iVar15 = 0;
          do {
            bVar5 = uVar6 != uVar13;
            *pbVar7 = (byte)(0xf0f >> (4 - uVar13 & 0x1f)) & *pbVar7 |
                      (byte)(((int)(uint)(ulong)bVar2 >> (uVar12 & 0x1f) & 0xfU) << (ulong)(uVar13 & 0x1f))
            ;
            iVar15 = iVar15 + 1;
            uVar16 = uVar13 + uVar11;
            uVar13 = uVar10;
            pbVar4 = (byte *)(pbVar7 + -1);
            if (bVar5) {
              uVar13 = uVar16;
              pbVar4 = (byte *)(pbVar7);
            }
            pbVar7 = (byte *)(pbVar4);
          } while (iVar15 != iVar1);
          uVar16 = *param_1;
        }
        if (uVar12 == uVar6) {
          pbVar18 = (byte *)(pbVar18 + -1);
          uVar12 = uVar10;
        }
        else {
          uVar12 = uVar12 + uVar11;
        }
        uVar14 = uVar14 + 1;
      } while (uVar14 < uVar16);
      uVar8 = (ulong)*(byte *)((long)param_1 + 0x13);
    }
    else if (bVar2 == 1) {
      pbVar18 = (byte *)(param_2 + (ulong)(uVar16 - 1 >> 3));
      uVar12 = uVar16 + 7;
      pbVar7 = (byte *)(param_2 + (ulong)(uVar3 - 1 >> 3));
      if ((param_4 >> 0x10 & 1) == 0) {
        uVar12 = ~uVar12;
        uVar10 = 7;
        uVar6 = ~(uVar3 + 7);
        uVar11 = 0;
        iVar15 = 1;
      }
      else {
        iVar15 = -1;
        uVar10 = 0;
        uVar6 = uVar3 + 7;
        uVar11 = 7;
      }
      uVar6 = uVar6 & 7;
      uVar12 = uVar12 & 7;
      if (uVar16 == 0) goto LAB_0096c2ec;
      uVar13 = 0;
      do {
        bVar2 = *pbVar18;
        if (0 < iVar1) {
          iVar9 = 0;
          do {
            bVar5 = uVar10 != uVar6;
            *pbVar7 = (byte)(0x7f7f >> (7 - uVar6 & 0x1f)) & *pbVar7 |
                      (byte)(((int)(uint)(ulong)bVar2 >> (uVar12 & 0x1f) & 1U) << (ulong)(uVar6 & 0x1f));
            iVar9 = iVar9 + 1;
            uVar16 = uVar6 + iVar15;
            uVar6 = uVar11;
            pbVar4 = (byte *)(pbVar7 + -1);
            if (bVar5) {
              uVar6 = uVar16;
              pbVar4 = (byte *)(pbVar7);
            }
            pbVar7 = (byte *)(pbVar4);
          } while (iVar9 != iVar1);
          uVar16 = *param_1;
        }
        if (uVar12 == uVar10) {
          pbVar18 = (byte *)(pbVar18 + -1);
          uVar12 = uVar11;
        }
        else {
          uVar12 = uVar12 + iVar15;
        }
        uVar13 = uVar13 + 1;
      } while (uVar13 < uVar16);
      uVar8 = (ulong)*(byte *)((long)param_1 + 0x13);
    }
    else {
      bVar2 = bVar2 >> 3;
      __src = (void *)(param_2 + (ulong)(uVar16 - 1) * (ulong)(uint)(ulong)bVar2);
      __n = (ulong)bVar2;
      pvVar19 = (void *)(param_2 + (ulong)(uVar3 - 1) * (ulong)(uint)(ulong)bVar2);
      if (uVar16 != 0) {
        lVar17 = -__n;
        uVar12 = 0;
        do {
          memcpy(auStack_10,__src,__n);
          if (0 < iVar1) {
            iVar15 = 0;
            __dest = pvVar19;
            do {
              iVar15 = iVar15 + 1;
              memcpy(__dest,auStack_10,__n);
              __dest = (void *)((long)__dest + lVar17);
            } while (iVar15 != iVar1);
            uVar16 = *param_1;
            pvVar19 = (void *)((long)pvVar19 + lVar17 + (ulong)(iVar1 - 1) * lVar17);
          }
          uVar12 = uVar12 + 1;
          __src = (void *)((long)__src + lVar17);
        } while (uVar12 < uVar16);
        uVar8 = (ulong)*(byte *)((long)param_1 + 0x13);
      }
    }
LAB_0096c29c:
    *param_1 = uVar3;
    if (7 < (uint)uVar8) {
      *(ulong *)(param_1 + 2) = (ulong)uVar3 * (uVar8 >> 3);
      goto LAB_0096c2b8;
    }
  }
  *(ulong *)(param_1 + 2) = uVar3 * uVar8 + 7 >> 3;
LAB_0096c2b8:
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_read_interlace_86c18c(0x86c18cUL, (void *)static_cast<void (*)(uint *, long, int, uint)>(&lift_c_png_do_read_interlace));
