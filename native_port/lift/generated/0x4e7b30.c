#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e9ecc(long *param_1);
// texClutCacheClearRect @ 0x4e7b30

/* XpTexClutMgr_Impl_texClutCacheClearRect(PS1_RECT const*) */

void __thiscall XpTexClutMgr_Impl_texClutCacheClearRect(XpTexClutMgr_Impl *self,PS1_RECT *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  int iVar7;
  undefined *puVar8;
  bool bVar9;
  XpTexClutMgr_Impl *pXVar10;
  XpTexClutMgr_Impl *pXVar11;
  long lVar12;
  undefined8 *puVar13;
  long *plVar14;
  ulong uVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;
  XpTexClutMgr_Impl *pXVar19;
  ulong uVar20;
  
  sVar5 = *(short *)(((unsigned char *)param_1) + 2);
  uVar18 = (uint)sVar5;
  sVar6 = *(short *)(((unsigned char *)param_1) + 6);
  uVar15 = *(ulong *)param_1;
  uVar1 = (int)sVar6 + (int)sVar5;
  if ((uint)(int)sVar5 <= uVar1 && uVar1 != (int)sVar5) {
    do {
      uVar20 = 0;
      pXVar10 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + (ulong)(uVar18 & 0x1ff) * 0x10 + 0xca810));
      while ((unsigned char *)pXVar10 != ((unsigned char *)self) + (ulong)(uVar18 & 0x1ff) * 0x10 + 0xca808) {
        pXVar19 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar10) + 8));
        uVar2 = *(uint *)(((unsigned char *)pXVar10) + 0x28) >> 0xc & 0x3f0;
        if ((int)uVar2 < (int)(short)uVar15 + (int)(short)(uVar15 >> 0x20)) {
          uVar17 = *(uint *)(((unsigned char *)pXVar10) + 0x28) >> 8 & 0xf;
          iVar16 = 0x10;
          if ((uVar17 != 0) && (uVar17 != 3)) {
            iVar16 = (uint)(uVar17 == 1) << 8;
          }
          if ((int)(short)uVar15 < (int)(iVar16 + uVar2)) {
            FUN_004e9ecc((long *)(pXVar10));
          }
        }
        if ((0x270 < uVar20 >> 3) ||
           (bVar9 = pXVar10 == pXVar19, uVar20 = uVar20 + 1, pXVar10 = pXVar19, bVar9)) break;
      }
      uVar18 = uVar18 + 1;
    } while (uVar18 != uVar1);
    uVar15 = (ulong)*(ushort *)param_1;
    uVar18 = (uint)*(short *)(((unsigned char *)param_1) + 2);
    sVar6 = *(short *)(((unsigned char *)param_1) + 6);
  }
  puVar8 = (decltype(puVar8))lift_load(&PTR_s_instance__00bc2508, 0, 8);
  uVar2 = (uint)(int)(short)uVar15 >> 6;
  uVar1 = uVar18 >> 8;
  iVar16 = ((int)(short)uVar15 + (int)*(short *)(((unsigned char *)param_1) + 4) + 0x3fU >> 6) - uVar2;
  iVar7 = (uVar18 + (int)sVar6 + 0xff >> 8) - uVar1;
  if (iVar16 == 0) {
    iVar16 = 1;
  }
  if (iVar7 == 0) {
    iVar7 = 1;
  }
  iVar4 = 0x10 - uVar2;
  if (iVar16 + uVar2 < 0x11) {
    iVar4 = iVar16;
  }
  iVar16 = 2 - uVar1;
  if (iVar7 + uVar1 < 3) {
    iVar16 = iVar7;
  }
  uVar18 = iVar16 + uVar1;
  if (uVar1 < uVar18) {
    do {
      if (uVar2 < iVar4 + uVar2) {
        uVar17 = uVar2;
        do {
          uVar3 = (uVar17 | uVar1 << 4) & 0x3f;
          uVar15 = 0;
          pXVar10 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + (ulong)uVar3 * 0x10 + 0xf4820));
          while ((unsigned char *)pXVar10 != ((unsigned char *)self) + (ulong)uVar3 * 0x10 + 0xf4818) {
            pXVar19 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar10) + 8));
            pXVar11 = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar10) + 0x10);
            lVar12 = *(long *)pXVar11;
            plVar14 = (long *)(*(long **)(((unsigned char *)pXVar10) + 0x18));
            *(long **)(lVar12 + 8) = plVar14;
            *plVar14 = lVar12;
            *(XpTexClutMgr_Impl **)pXVar11 = pXVar11;
            lVar12 = *(long *)pXVar10;
            plVar14 = (long *)(*(long **)(((unsigned char *)pXVar10) + 8));
            *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar10) + 0x18) = pXVar11;
            *(long **)(lVar12 + 8) = plVar14;
            *plVar14 = lVar12;
            *(XpTexClutMgr_Impl **)pXVar10 = pXVar10;
            *(XpTexClutMgr_Impl **)(((unsigned char *)pXVar10) + 8) = pXVar10;
            *(undefined4 *)(((unsigned char *)pXVar10) + 0x28) = 0;
            *(long *)(((unsigned char *)pXVar10) + 0x20) = 0;
            lVar12 = *(long *)puVar8;
            puVar13 = (undefined8 *)(*(undefined8 **)(lVar12 + 0xf4c20));
            *(undefined8 **)(((unsigned char *)pXVar10) + 8) = puVar13;
            *puVar13 = (undefined8)(pXVar10);
            *(long *)pXVar10 = lVar12 + 0xf4c18;
            *(XpTexClutMgr_Impl **)(lVar12 + 0xf4c20) = pXVar10;
            if ((0x270 < uVar15 >> 3) ||
               (bVar9 = pXVar10 == pXVar19, uVar15 = uVar15 + 1, pXVar10 = pXVar19, bVar9)) break;
          }
          uVar17 = uVar17 + 1;
        } while (uVar17 < iVar4 + uVar2);
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < uVar18);
  }
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_texClutCacheClearRect(0x3e7b30UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *, PS1_RECT *)>(&XpTexClutMgr_Impl_texClutCacheClearRect));
