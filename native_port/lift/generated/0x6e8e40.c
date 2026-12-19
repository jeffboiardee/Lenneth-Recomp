#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleOut @ 0x6e8e40

/* Title_TitleOut(ACTIONDATA*) */

void __thiscall Title_TitleOut(Title *self,ACTIONDATA *param_1)

{
  long lVar1;
  unsigned char TVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined *puVar12;
  undefined *puVar13;
  undefined8 uVar14;
  uint *puVar15;
  undefined8 *puVar16;
  char cVar17;
  uint uVar18;
  undefined2 *puVar19;
  long lVar20;
  long lVar21;
  long lVar22;
  ulong *puVar23;
  ulong uVar24;
  int iVar25;
  Title *pTVar26;
  short sVar27;
  uint uVar28;
  
  puVar13 = (decltype(puVar13))lift_load(&PTR_FldDB_00bc4348, 0, 8);
  puVar11 = (decltype(puVar11))lift_load(&PTR_obi_00bc06b8, 0, 8);
  TVar2 = ((unsigned char *)self)[8];
  uVar18 = (uint)(byte)TVar2;
  if (((byte)TVar2 & 1) == 0) {
    uVar18 = (byte)TVar2 | 1;
    ((unsigned char *)self)[8] = SUB41(uVar18,0);
    uVar14 = (decltype(uVar14))lift_load(&DAT_00a03300, 0, 8);
    if (puVar13[(long)*(int *)puVar11 * 0x80 + 0x31] == -0x10) {
      ((unsigned char *)self)[8] = (unsigned char)((byte)TVar2 | 5);
      *(undefined8 *)(((unsigned char *)self) + 0x20) = uVar14;
      uVar14 = (decltype(uVar14))malloc_high(0x200);
      *(undefined8 *)(((unsigned char *)self) + 0x10) = uVar14;
      puVar15 = (uint *)malloc_high((long)*(short *)(((unsigned char *)self) + 0x24) << 1);
      *(uint **)(((unsigned char *)self) + 0x18) = puVar15;
      XpPs1VRam_storeImage((PS1_RECT *)(((unsigned char *)self) + 0x20),puVar15);
      *(undefined8 *)(((unsigned char *)self) + 0x38) = lift_load(&DAT_00a1ab58, 0, 8);
      uVar14 = (decltype(uVar14))malloc_high(0x20);
      *(undefined8 *)(((unsigned char *)self) + 0x28) = uVar14;
      puVar15 = (uint *)malloc_high((long)*(short *)(((unsigned char *)self) + 0x3c) << 1);
      *(uint **)(((unsigned char *)self) + 0x30) = puVar15;
      XpPs1VRam_storeImage((PS1_RECT *)(((unsigned char *)self) + 0x38),puVar15);
      puVar19 = (undefined2 *)(*(undefined2 **)(((unsigned char *)self) + 0x10));
      *puVar19 = 0;
      if (1 < *(short *)(((unsigned char *)self) + 0x24)) {
        lVar21 = 1;
        do {
          puVar19[lVar21] = 0x7bde;
          lVar21 = lVar21 + 1;
        } while ((int)lVar21 < (int)*(short *)(((unsigned char *)self) + 0x24));
      }
      XpPs1VRam_loadClut((PS1_RECT *)(((unsigned char *)self) + 0x20),*(uint **)(((unsigned char *)self) + 0x10));
      puVar19 = (undefined2 *)(*(undefined2 **)(((unsigned char *)self) + 0x28));
      *puVar19 = 0;
      if (1 < *(short *)(((unsigned char *)self) + 0x3c)) {
        lVar21 = 1;
        do {
          puVar19[lVar21] = 0x7bde;
          lVar21 = lVar21 + 1;
        } while ((int)lVar21 < (int)*(short *)(((unsigned char *)self) + 0x3c));
      }
      XpPs1VRam_loadClut((PS1_RECT *)(((unsigned char *)self) + 0x38),*(uint **)(((unsigned char *)self) + 0x28));
      *(undefined4 *)(((unsigned char *)self) + 0x4e) = 0x3c0000;
      return;
    }
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  }
  if (LIFT_DATA_PTR_BYTE(0xac5800) != '\0') {
    *(undefined8 *)self = 0;
    if ((uVar18 >> 2 & 1) != 0) {
      XpPs1VRam_loadClut((PS1_RECT *)(((unsigned char *)self) + 0x20),*(uint **)(((unsigned char *)self) + 0x18));
      XpPs1VRam_loadClut((PS1_RECT *)(((unsigned char *)self) + 0x38),*(uint **)(((unsigned char *)self) + 0x30));
      xpLibgpu_DrawSync(0);
    }
    pTVar26 = (Title *)(((unsigned char *)self) + 0x10);
    if (*(void **)pTVar26 != (void *)0x0) {
      free(*(void **)pTVar26);
      *(undefined8 *)pTVar26 = 0;
    }
    if (*(void **)(((unsigned char *)self) + 0x18) != (void *)0x0) {
      free(*(void **)(((unsigned char *)self) + 0x18));
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
    }
    if (*(void **)(((unsigned char *)self) + 0x28) != (void *)0x0) {
      free(*(void **)(((unsigned char *)self) + 0x28));
      *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
    }
    if (*(void **)(((unsigned char *)self) + 0x30) != (void *)0x0) {
      free(*(void **)(((unsigned char *)self) + 0x30));
      *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
    }
    *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
    *(undefined8 *)pTVar26 = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
    return;
  }
  if ((uVar18 >> 2 & 1) != 0) {
    sVar27 = *(short *)(((unsigned char *)self) + 0x50);
    uVar28 = (uint)(short)(*(short *)(((unsigned char *)self) + 0x4e) + 1);
    *(short *)(((unsigned char *)self) + 0x4e) = *(short *)(((unsigned char *)self) + 0x4e) + 1;
    if ((int)sVar27 < (int)uVar28) {
      ((unsigned char *)self)[8] = (unsigned char)((byte)uVar18 & 0xfb);
      free(*(void **)(((unsigned char *)self) + 0x10));
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
      free(*(void **)(((unsigned char *)self) + 0x18));
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
      free(*(void **)(((unsigned char *)self) + 0x28));
      *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
      free(*(void **)(((unsigned char *)self) + 0x30));
      *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
    }
    else {
      sVar6 = *(short *)(((unsigned char *)self) + 0x24);
      lVar21 = *(long *)(((unsigned char *)self) + 0x10);
      lVar1 = *(long *)(((unsigned char *)self) + 0x18);
      puVar15 = (uint *)(malloc((long)sVar6 << 1));
      *(undefined2 *)puVar15 = 0;
      if (1 < (long)sVar6) {
        lVar20 = 1;
        while( true ) {
          lVar22 = lVar20 * 2;
          uVar4 = *(ushort *)(lVar21 + lVar22);
          uVar5 = *(ushort *)(lVar1 + lVar22);
          iVar25 = (int)(short)uVar28;
          uVar18 = uVar4 & 0x3e0;
          iVar9 = (int)sVar27;
          sVar27 = 0;
          if (iVar9 != 0) {
            sVar27 = (short)((int)(((uVar5 & 0x1f) - (uVar4 & 0x1f)) * iVar25) / iVar9);
          }
          sVar6 = 0;
          if (iVar9 != 0) {
            sVar6 = (short)((int)(((uVar5 & 0x3e0) - uVar18) * iVar25) / iVar9);
          }
          sVar7 = 0;
          if (iVar9 != 0) {
            sVar7 = (short)((int)(((uVar5 & 0x7c00) - (uVar4 & 0x7c00)) * iVar25) / iVar9);
          }
          *(ushort *)((long)puVar15 + lVar22) =
               uVar4 & 0x8000 | sVar6 + (short)uVar18 & 0x3e0U | uVar4 + sVar27 & 0x1f |
               sVar7 + (short)(uVar4 & 0x7c00) & 0x7c00U;
          if ((int)*(short *)(((unsigned char *)self) + 0x24) <= (int)lVar20 + 1) break;
          uVar28 = (uint)*(ushort *)(((unsigned char *)self) + 0x4e);
          sVar27 = *(short *)(((unsigned char *)self) + 0x50);
          lVar20 = lVar20 + 1;
        }
      }
      XpPs1VRam_loadClut((PS1_RECT *)(((unsigned char *)self) + 0x20),puVar15);
      xpLibgpu_DrawSync(0);
      free(puVar15);
      sVar27 = *(short *)(((unsigned char *)self) + 0x3c);
      lVar21 = *(long *)(((unsigned char *)self) + 0x28);
      lVar1 = *(long *)(((unsigned char *)self) + 0x30);
      puVar15 = (uint *)(malloc((long)sVar27 << 1));
      *(undefined2 *)puVar15 = 0;
      if (1 < (long)sVar27) {
        lVar20 = 1;
        do {
          lVar22 = lVar20 * 2;
          uVar4 = *(ushort *)(lVar21 + lVar22);
          uVar5 = *(ushort *)(lVar1 + lVar22);
          sVar27 = *(short *)(((unsigned char *)self) + 0x4e);
          sVar6 = *(short *)(((unsigned char *)self) + 0x50);
          uVar18 = uVar4 & 0x3e0;
          sVar7 = 0;
          if (sVar6 != 0) {
            sVar7 = (short)((int)(((uVar5 & 0x1f) - (uVar4 & 0x1f)) * (int)sVar27) / (int)sVar6);
          }
          sVar8 = 0;
          iVar25 = (int)sVar6;
          if (iVar25 != 0) {
            sVar8 = (short)((int)(((uVar5 & 0x3e0) - uVar18) * (int)sVar27) / iVar25);
          }
          sVar6 = 0;
          if (iVar25 != 0) {
            sVar6 = (short)((int)(((uVar5 & 0x7c00) - (uVar4 & 0x7c00)) * (int)sVar27) / iVar25);
          }
          *(ushort *)((long)puVar15 + lVar22) =
               uVar4 & 0x8000 | sVar8 + (short)uVar18 & 0x3e0U | uVar4 + sVar7 & 0x1f |
               sVar6 + (short)(uVar4 & 0x7c00) & 0x7c00U;
          lVar20 = lVar20 + 1;
        } while ((int)lVar20 < (int)*(short *)(((unsigned char *)self) + 0x3c));
      }
      XpPs1VRam_loadClut((PS1_RECT *)(((unsigned char *)self) + 0x38),puVar15);
      xpLibgpu_DrawSync(0);
      free(puVar15);
    }
  }
  puVar10 = (decltype(puVar10))lift_load(&PTR_pPrim_00bc00f0, 0, 8);
  if (((unsigned char *)self)[0x52] == (unsigned char)0x1) {
    if (puVar13[0x31] == '\0') {
      *(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) = *(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) | 0x8000;
      goto LAB_006e9364;
    }
    cVar17 = puVar13[0x31] + -8;
  }
  else {
    if (((unsigned char *)self)[0x52] != (unsigned char)0x0) goto LAB_006e9364;
    if (0xef < (byte)puVar13[(long)*(int *)puVar11 * 0x80 + 0x31]) {
      if ((((unsigned char *)self)[8] >> 1 & 1) == 0) {
        puVar13[0x33] = 0xf0;
        *(undefined2 *)(puVar13 + 0x31) = 0xf0f0;
        puVar16 = (undefined8 *)Title_GetActionBuffer();
        *puVar16 = (undefined8)(lift_load(&PTR_TitleMenuOut_00bc5f58, 0, 8));
        *(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) = *(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) & 0xffffdfff;
        ((unsigned char *)self)[8] = (unsigned char)(((unsigned char *)self)[8] | 2);
      }
      goto LAB_006e9364;
    }
    cVar17 = puVar13[0x31] + '\b';
  }
  puVar23 = (ulong *)(*(ulong **)lift_load(&PTR_pPrim_00bc00f0, 0, 8));
  puVar13[0x31] = cVar17;
  puVar13[0x33] = cVar17;
  puVar13[0x32] = cVar17;
  *(undefined1 *)((long)puVar23 + 0xb) = 0x40;
  *puVar23 = *puVar23 | 3;
  uVar14 = (decltype(uVar14))lift_load(&DAT_00a1ab50, 0, 8);
  *(undefined *)(puVar23 + 1) = puVar13[0x31];
  *(undefined *)((long)puVar23 + 9) = puVar13[0x32];
  uVar3 = puVar13[0x33];
  *(undefined8 *)((long)puVar23 + 0xc) = uVar14;
  *(undefined1 *)((long)puVar23 + 10) = uVar3;
  puVar12 = (decltype(puVar12))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
  *puVar23 = *(ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + (long)*(int *)puVar11 * 0xa00) | 3;
  iVar25 = *(int *)puVar11;
  uVar24 = *(ulong *)(puVar12 + (long)iVar25 * 0xa00);
  *(long *)puVar10 = *(long *)puVar10 + 0x18;
  *(ulong *)(puVar12 + (long)iVar25 * 0xa00) = (ulong)puVar23 & 0xfffffffffffffffc | uVar24 & 3;
LAB_006e9364:
  *(undefined2 *)(puVar13 + 0x31) = 0;
  puVar13[0xb1] = 0;
  *(undefined2 *)(puVar13 + 0xb2) = 0;
  puVar13[0x33] = 0;
  return;
}


static lift_fn_register lift_reg_Title_TitleOut(0x5e8e40UL, (void *)static_cast<void (*)(Title *, ACTIONDATA *)>(&Title_TitleOut));
