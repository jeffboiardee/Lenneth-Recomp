#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_scvtf(...);
// Action @ 0x3e4924

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CSprSSBP_StInfoSSAE_Action() */

void __thiscall CSprSSBP_StInfoSSAE_Action(StInfoSSAE *self)

{
  long lVar1;
  unsigned char SVar2;
  undefined8 uVar3;
  undefined *puVar4;
  bool bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined2 *puVar9;
  undefined8 *puVar10;
  ulong uVar11;
  int iVar12;
  int iVar13;
  long lVar14;
  float fVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  int local_6c;
  undefined8 local_68;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc1f68, 0, 8);
  SVar2 = ((unsigned char *)self)[5];
  if (*(long *)lift_load(&PTR_s_pInstance_00bc1f68, 0, 8) == 0) {
                    /* try { // try from 003e4960 to 003e4a8f has its CatchHandler @ 003e4e6c */
    puVar9 = (undefined2 *)(lift_new(0x74));
    *puVar9 = 0;
    *(undefined1 *)(puVar9 + 1) = 0;
    *(undefined1 *)(puVar9 + 0x38) = 0;
    *(undefined8 *)(puVar9 + 2) = 0;
    *(undefined8 *)((long)puVar9 + 9) = 0;
    *(undefined8 *)(puVar9 + 0xe) = 0;
    *(undefined8 *)(puVar9 + 10) = 0;
    *(undefined8 *)(puVar9 + 0x16) = 0;
    *(undefined8 *)(puVar9 + 0x12) = 0;
    *(undefined8 *)(puVar9 + 0x1e) = 0;
    *(undefined8 *)(puVar9 + 0x1a) = 0;
    *(undefined8 *)((long)puVar9 + 0x47) = 0;
    *(undefined8 *)((long)puVar9 + 0x3f) = 0;
    *(undefined8 *)(puVar9 + 0x2c) = 0;
    *(undefined8 *)(puVar9 + 0x28) = 0;
    *(undefined8 *)(puVar9 + 0x34) = 0;
    *(undefined8 *)(puVar9 + 0x30) = 0;
    *(undefined2 **)puVar4 = puVar9;
  }
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  uVar16 = *(undefined8 *)(((unsigned char *)self) + 0x48);
  puVar10 = (undefined8 *)(*(undefined8 **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (puVar10 == (undefined8 *)0x0) {
    puVar10 = (undefined8 *)(lift_new(0x2e0));
    uVar3 = (decltype(uVar3))lift_load(&_UNK_009c7348, 0, 8);
    uVar17 = (decltype(uVar17))lift_load(&_DAT_009c7340, 0, 8);
    puVar10[9] = (undefined8)(0);
    puVar10[8] = (undefined8)(0);
    puVar10[0xb] = (undefined8)(0);
    puVar10[10] = (undefined8)(0);
    puVar10[5] = (undefined8)(0);
    puVar10[4] = (undefined8)(0);
    puVar10[7] = (undefined8)(0);
    puVar10[6] = (undefined8)(0);
    puVar10[1] = (undefined8)(0);
    *puVar10 = (undefined8)(0);
    puVar10[3] = (undefined8)(0);
    puVar10[2] = (undefined8)(0);
    lVar14 = 0;
    do {
      lVar1 = lVar14 + 0x14;
      *(undefined8 *)((long)puVar10 + lVar14 + 0x68) = uVar3;
      *(undefined8 *)((long)puVar10 + lVar14 + 0x60) = uVar17;
      *(undefined2 *)((long)puVar10 + lVar14 + 0x70) = 0;
      lVar14 = lVar1;
    } while (lVar1 != 0x280);
    *(undefined1 *)(puVar10 + 0xe) = 1;
    *(undefined8 **)puVar4 = puVar10;
  }
  if (*(char *)((long)puVar10 + (long)(*(int *)(((unsigned char *)self) + 0x30d4) % 0x20) * 0x14 + 0x70) != '\0') {
    uVar17 = *(undefined8 *)((long)puVar10 + (long)(*(int *)(((unsigned char *)self) + 0x30d4) % 0x20) * 0x14 + 0x60);
    uVar16 = (decltype(uVar16))CONCAT44(lift_f32hi((uint64_t)(uVar16)) + lift_f32hi((uint64_t)(uVar17)),
                      lift_f32lo((uint64_t)(uVar16)) + lift_f32lo((uint64_t)(uVar17)));
  }
  fVar22 = lift_f32hi((uint64_t)(uVar16));
  fVar20 = lift_f32lo((uint64_t)(uVar16));
  *(ulong *)(((unsigned char *)self) + 0x3110) =
       CONCAT44(fVar22 + lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x7c))),
                fVar20 + lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x7c)));
  *(ulong *)(((unsigned char *)self) + 0x3108) =
       CONCAT44(fVar22 + lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x70))),
                fVar20 + lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x70)));
  *(undefined4 *)(((unsigned char *)self) + 0xc) = 0;
  if (SVar2 != (unsigned char)0x0) {
    if (((((unsigned char *)self)[6] == (unsigned char)0x0) && (*(long *)(((unsigned char *)self) + 0x30) == 0)) &&
       (*(FLabel **)(((unsigned char *)self) + 0x8d8) != (FLabel *)0x0)) {
      FLabel_setAlpha(*(FLabel **)(((unsigned char *)self) + 0x8d8),0xff);
    }
    local_68 = 0;
    local_6c = 0;
                    /* try { // try from 003e4a98 to 003e4aaf has its CatchHandler @ 003e4e64 */
    bVar6 = CSprSSBP_StInfoSSAE_isHit(self,(int *)((long)&local_68 + 4),(int *)&local_68,&local_6c);
    uVar16 = (decltype(uVar16))CONCAT44(local_6c,(int)local_68);
                    /* try { // try from 003e4ac4 to 003e4ac7 has its CatchHandler @ 003e4e60 */
    bVar7 = CCursor_IsRelease(*(int *)(((unsigned char *)self) + 0x18));
                    /* try { // try from 003e4ad0 to 003e4ad3 has its CatchHandler @ 003e4e5c */
    bVar8 = CCursor_IsTrig(*(int *)(((unsigned char *)self) + 0x18));
    iVar12 = (*(uint32_t *)((char *)&local_68 + 4));
                    /* try { // try from 003e4adc to 003e4d77 has its CatchHandler @ 003e4e68 */
    uVar11 = (decltype(uVar11))CCursor_IsPush((*(uint32_t *)((char *)&local_68 + 4)));
    if (((unsigned char *)self)[0x30f4] == (unsigned char)0x0) {
      iVar13 = *(int *)(((unsigned char *)self) + 0x30f8);
      uVar11 = uVar11 & 0xffffffff;
      *(undefined4 *)(((unsigned char *)self) + 0x30f8) = 0;
      bVar6 = bVar6 | 0 < iVar13;
      bVar7 = bVar7 | 0 < iVar13;
      puVar10 = (undefined8 *)(*(undefined8 **)puVar4);
    }
    else {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x30f4) = 0x0;
      iVar13 = *(int *)(((unsigned char *)self) + 0x30f8);
      bVar6 = 1;
      uVar11 = 1;
      *(int *)(((unsigned char *)self) + 0x30f8) = iVar13 + 1;
      bVar8 = bVar8 | iVar13 == 0;
      puVar10 = (undefined8 *)(*(undefined8 **)puVar4);
    }
    if (puVar10 == (undefined8 *)0x0) {
      puVar10 = (undefined8 *)(lift_new(0x2e0));
      uVar3 = (decltype(uVar3))lift_load(&_UNK_009c7348, 0, 8);
      uVar17 = (decltype(uVar17))lift_load(&_DAT_009c7340, 0, 8);
      puVar10[9] = (undefined8)(0);
      puVar10[8] = (undefined8)(0);
      puVar10[0xb] = (undefined8)(0);
      puVar10[10] = (undefined8)(0);
      puVar10[5] = (undefined8)(0);
      puVar10[4] = (undefined8)(0);
      puVar10[7] = (undefined8)(0);
      puVar10[6] = (undefined8)(0);
      puVar10[1] = (undefined8)(0);
      *puVar10 = (undefined8)(0);
      puVar10[3] = (undefined8)(0);
      puVar10[2] = (undefined8)(0);
      lVar14 = 0;
      do {
        lVar1 = lVar14 + 0x14;
        *(undefined8 *)((long)puVar10 + lVar14 + 0x68) = uVar3;
        *(undefined8 *)((long)puVar10 + lVar14 + 0x60) = uVar17;
        *(undefined2 *)((long)puVar10 + lVar14 + 0x70) = 0;
        lVar14 = lVar1;
      } while (lVar1 != 0x280);
      *(undefined1 *)(puVar10 + 0xe) = 1;
      *(undefined8 **)puVar4 = puVar10;
    }
    if (*(char *)((long)puVar10 + (long)(*(int *)(((unsigned char *)self) + 0x30d4) % 0x20) * 0x14 + 0x71) == '\0' &&
        ((bVar6 ^ 0xff) & 1) == 0) {
      if ((uVar11 & 1) != 0) {
        iVar13 = *(int *)(((unsigned char *)self) + 0x14);
        *(int *)(((unsigned char *)self) + 0x18) = iVar12;
        if (iVar13 == 0) {
          *(undefined2 *)(((unsigned char *)self) + 0x10) = 0;
          if (((bVar8 & 1) != 0) && (((unsigned char *)self)[6] != (unsigned char)0x0)) {
            *(unsigned char *)((char *)((unsigned char *)self) + 0xd) = 0x1;
            *(unsigned char *)((char *)((unsigned char *)self) + 0x10) = 0x1;
          }
          if ((((unsigned char *)self)[0x1c] != (unsigned char)0x0) && (((unsigned char *)self)[0x29] == (unsigned char)0x0)) {
            if (((unsigned char *)self)[0x2b] == (unsigned char)0x0) {
              *(unsigned char *)((char *)((unsigned char *)self) + 0x2a) = 0x1;
            }
            if ((((unsigned char *)self)[0xd] != (unsigned char)0x0) || (((unsigned char *)self)[0x2a] == (unsigned char)0x0)) {
              iVar12 = *(int *)(((unsigned char *)self) + 0x20);
              if ((-1 < iVar12) && (iVar12 < *(int *)(((unsigned char *)self) + 0xc4))) {
                *(int *)(((unsigned char *)self) + 0x24) = iVar12;
                *(int *)(((unsigned char *)self) + 0x38) = iVar12;
                CSprSSBP_StInfoSSAE_setAnimeInfo(self,iVar12);
                iVar12 = *(int *)(((unsigned char *)self) + 0x20);
              }
              CSprSSBP_StInfoSSAE_setAnimeInfo(self,iVar12);
              *(undefined4 *)(((unsigned char *)self) + 0x98) = 0;
              *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x1;
              *(undefined2 *)(((unsigned char *)self) + 0xa2) = 0;
              if (((unsigned char *)self)[0x2a] == (unsigned char)0x0) {
                *(unsigned char *)((char *)((unsigned char *)self) + 0xd) = 0x1;
                *(unsigned char *)((char *)((unsigned char *)self) + 0x10) = 0x1;
                *(unsigned char *)((char *)((unsigned char *)self) + 0x2a) = 0x1;
              }
            }
          }
          iVar13 = *(int *)(((unsigned char *)self) + 0x14);
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0xe) = 0x1;
        if (((iVar13 == 0x14) && (((unsigned char *)self)[0x10] != (unsigned char)0x0)) && (((unsigned char *)self)[0x11] == (unsigned char)0x0)
           ) {
          *(unsigned char *)((char *)((unsigned char *)self) + 0xf) = 0x1;
        }
        *(int *)(((unsigned char *)self) + 0x14) = iVar13 + 1;
        fVar18 = fVar20 + lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x70));
        fVar19 = fVar22 + lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x70)));
        fVar15 = (fVar20 + *(float *)(((unsigned char *)self) + 0x7c)) - fVar18;
        if ((0.0 < fVar15) && (fVar21 = (fVar22 + *(float *)(((unsigned char *)self) + 0x80)) - fVar19, 0.0 < fVar21))
        {
          uVar16 = (decltype(uVar16))NEON_scvtf(uVar16,4);
          *(ulong *)(((unsigned char *)self) + 0x30e8) =
               CONCAT44((lift_f32hi((uint64_t)(uVar16)) - fVar19) / fVar21,
                        (lift_f32lo((uint64_t)(uVar16)) - fVar18) / fVar15);
        }
        goto LAB_003e4e30;
      }
      if ((bVar7 & 1) == 0) {
        if (((unsigned char *)self)[0x10] == (unsigned char)0x0) goto LAB_003e4e30;
        bVar5 = false;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x10) = 0x0;
      }
      else {
        if ((*(int *)(((unsigned char *)self) + 0x14) < 1) || (((unsigned char *)self)[0x10] == (unsigned char)0x0)) goto LAB_003e4cbc;
        bVar5 = false;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x10) = 0x0;
        if (((unsigned char *)self)[0x11] == (unsigned char)0x0) {
          bVar5 = false;
          *(unsigned char *)((char *)((unsigned char *)self) + 0xc) = 0x1;
        }
      }
    }
    else if (*(int *)(((unsigned char *)self) + 0x14) < 1) {
LAB_003e4cbc:
      bVar5 = true;
    }
    else {
      SVar2 = ((unsigned char *)self)[0x10];
      *(unsigned char *)((char *)((unsigned char *)self) + 0x10) = 0x0;
      bVar5 = SVar2 == (unsigned char)0x0;
    }
    *(undefined4 *)(((unsigned char *)self) + 0x14) = 0;
    if ((((unsigned char *)self)[0x1c] != (unsigned char)0x0) && (!bVar5)) {
      if (((unsigned char *)self)[0x28] == (unsigned char)0x0) {
        *(undefined2 *)(((unsigned char *)self) + 0x29) = 0;
        CSprSSBP_StInfoSSAE_setAnimeInfo(self,*(int *)(((unsigned char *)self) + 0x20));
        *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x1;
        iVar12 = *(int *)(((unsigned char *)self) + 0x94) + -1;
        *(undefined4 *)(((unsigned char *)self) + 0x98) = 0;
        *(undefined2 *)(((unsigned char *)self) + 0xa2) = 0x100;
        if (iVar12 < 0) {
          if (((unsigned char *)self)[0x1c] != (unsigned char)0x0) {
            if (*(int *)(((unsigned char *)self) + 0x38) == *(int *)(((unsigned char *)self) + 0x24)) {
              *(undefined4 *)(((unsigned char *)self) + 0x9c) = 0;
              lVar14 = *(long *)(((unsigned char *)self) + 0x30);
              goto joined_r0x003e4d68;
            }
            CSprSSBP_StInfoSSAE_setAnimeInfo(self,*(int *)(((unsigned char *)self) + 0x24));
          }
          iVar12 = 0;
          *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
        }
        *(int *)(((unsigned char *)self) + 0x9c) = iVar12;
        lVar14 = *(long *)(((unsigned char *)self) + 0x30);
        goto joined_r0x003e4d68;
      }
      if (((unsigned char *)self)[0x29] == (unsigned char)0x0) {
        *(undefined4 *)(((unsigned char *)self) + 0x98) = 0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0xa0) = 0x0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0xa3) = 0x1;
        *(unsigned char *)((char *)((unsigned char *)self) + 0x29) = 0x1;
        lVar14 = *(long *)(((unsigned char *)self) + 0x30);
        goto joined_r0x003e4d68;
      }
    }
  }
LAB_003e4e30:
  lVar14 = *(long *)(((unsigned char *)self) + 0x30);
joined_r0x003e4d68:
  if ((lVar14 == 0) && (*(FLabel **)(((unsigned char *)self) + 0x8d8) != (FLabel *)0x0)) {
                    /* try { // try from 003e4d94 to 003e4d9f has its CatchHandler @ 003e4e6c */
    FLabel_setPosition(*(FLabel **)(((unsigned char *)self) + 0x8d8),fVar20,fVar22);
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_Action(0x2e4924UL, (void *)static_cast<void (*)(StInfoSSAE *)>(&CSprSSBP_StInfoSSAE_Action));
