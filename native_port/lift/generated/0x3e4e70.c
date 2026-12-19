#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_scvtf(...);
// drawSprites @ 0x3e4e70

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CSprSSBP_drawSprites(CSprSSBP::StInfoSSAE*) */

void __thiscall CSprSSBP_drawSprites(CSprSSBP *self,StInfoSSAE *param_1)

{
  long lVar1;
  StInfoSSAE *pSVar2;
  uint uVar3;
  unsigned char SVar4;
  long lVar5;
  undefined8 uVar6;
  undefined *puVar7;
  undefined8 *puVar8;
  float *pfVar9;
  long lVar10;
  FLabel *this_00;
  long *plVar11;
  int iVar12;
  uint uVar13;
  float *pfVar14;
  float fVar15;
  undefined8 uVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float local_60;
  float fStack_5c;
  long local_58;
  
  puVar7 = (decltype(puVar7))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  lVar5 = tpidr_el0;
  local_58 = *(long *)(lVar5 + 0x28);
  fVar15 = *(float *)(((unsigned char *)self) + 0x94);
  fVar17 = *(float *)(((unsigned char *)self) + 0x98);
  fVar18 = *(float *)(((unsigned char *)param_1) + 0x3c);
  fVar19 = *(float *)(((unsigned char *)param_1) + 0x40);
  puVar8 = (undefined8 *)(*(undefined8 **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (puVar8 == (undefined8 *)0x0) {
    puVar8 = (undefined8 *)(lift_new(0x2e0));
    uVar6 = (decltype(uVar6))lift_load(&_UNK_009c7348, 0, 8);
    uVar16 = (decltype(uVar16))lift_load(&_DAT_009c7340, 0, 8);
    puVar8[1] = (undefined8)(0);
    *puVar8 = (undefined8)(0);
    puVar8[3] = (undefined8)(0);
    puVar8[2] = (undefined8)(0);
    puVar8[5] = (undefined8)(0);
    puVar8[4] = (undefined8)(0);
    puVar8[7] = (undefined8)(0);
    puVar8[6] = (undefined8)(0);
    puVar8[9] = (undefined8)(0);
    puVar8[8] = (undefined8)(0);
    puVar8[0xb] = (undefined8)(0);
    puVar8[10] = (undefined8)(0);
    lVar10 = 0;
    do {
      lVar1 = lVar10 + 0x14;
      *(undefined8 *)((long)puVar8 + lVar10 + 0x68) = uVar6;
      *(undefined8 *)((long)puVar8 + lVar10 + 0x60) = uVar16;
      *(undefined2 *)((long)puVar8 + lVar10 + 0x70) = 0;
      lVar10 = lVar1;
    } while (lVar1 != 0x280);
    *(undefined1 *)(puVar8 + 0xe) = 1;
    *(undefined8 **)puVar7 = puVar8;
  }
  pfVar14 = (float *)(*(float **)(((unsigned char *)param_1) + 0x30));
  fVar18 = fVar15 + fVar18 +
           *(float *)((long)puVar8 + (long)(*(int *)(((unsigned char *)param_1) + 0x30d4) % 0x20) * 0x14 + 0x60);
  fVar17 = 719.0 - (fVar17 + fVar19 +
                   *(float *)((long)puVar8 + (long)(*(int *)(((unsigned char *)param_1) + 0x30d4) % 0x20) * 0x14 + 100)
                   );
  local_60 = fVar18;
  fStack_5c = fVar17;
  /* NOTE: hand-fixed: local_60/fStack_5c are one Vec2 on the original stack; pass a contiguous pair. */
  float pos_vec2[2] = {local_60, fStack_5c};
                    /* try { // try from 003e4f58 to 003e4f5f has its CatchHandler @ 003e51a4 */
  lift_icall((void *)(**(long **)(pfVar14 + 0x12) + 0x98), *(long **)(pfVar14 + 0x12),pos_vec2);
  pfVar9 = (float *)lift_icall((void *)(**(long **)(pfVar14 + 0x12) + 0x158), *(long **)(pfVar14 + 0x12));
  pfVar14[6] = *pfVar9;
  lVar10 = lift_icall((void *)(**(long **)(pfVar14 + 0x12) + 0x158), *(long **)(pfVar14 + 0x12));
  fVar15 = *(float *)(lVar10 + 4);
  *pfVar14 = fVar18;
  pfVar14[1] = fVar17;
  pfVar14[7] = fVar15;
  lift_icall((void *)(**(long **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48) + 0x18), *(long **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48),
             (long)(*(float *)(((unsigned char *)param_1) + 0x44) + (float)*(int *)(((unsigned char *)self) + 0xc)));
  if (*(long *)(((unsigned char *)param_1) + (long)(int)*(float *)(((unsigned char *)param_1) + 0x90) * 8 + 0x4d0) != 0) {
    lVar10 = (decltype(lVar10))ss_Player_getSpriteData(*(Player **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48),
                        (int)*(float *)(((unsigned char *)param_1) + 0x90));
    uVar16 = (decltype(uVar16))NEON_scvtf(CONCAT44((int)lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_1) + 0x88))),
                                 (int)lift_f32lo(*(undefined8 *)(((unsigned char *)param_1) + 0x88))),4);
    *(undefined8 *)(lVar10 + 0x3f4) = uVar16;
  }
  ss_Player_animePause(*(Player **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48));
  ss_Player_setFrameNo(*(Player **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48),*(int *)(((unsigned char *)param_1) + 0x9c));
  /* NOTE: hand-fixed: setRotation(float) (+0x170) and setScale(float, float) (+0x90) on the player (x0 = sprite+0x48),
     floats in s0/s1 (disasm 0x2e500c-0x2e5038); Ghidra dropped the receiver and typed the floats undefined4. */
  {
    long *player = *(long **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48);
    lift_icall((void *)(*player + 0x170), player, *(float *)(((unsigned char *)param_1) + 0x68));
    lift_icall((void *)(*player + 0x90), player, *(float *)(((unsigned char *)param_1) + 0x54),
               *(float *)(((unsigned char *)param_1) + 0x58));
  }
  puVar8 = (undefined8 *)(*(undefined8 **)puVar7);
  SVar4 = ((unsigned char *)param_1)[0x6f];
  uVar13 = (uint)(byte)SVar4;
  if (puVar8 == (undefined8 *)0x0) {
    puVar8 = (undefined8 *)(lift_new(0x2e0));
    uVar6 = (decltype(uVar6))lift_load(&_UNK_009c7348, 0, 8);
    uVar16 = (decltype(uVar16))lift_load(&_DAT_009c7340, 0, 8);
    puVar8[1] = (undefined8)(0);
    *puVar8 = (undefined8)(0);
    puVar8[3] = (undefined8)(0);
    puVar8[2] = (undefined8)(0);
    puVar8[5] = (undefined8)(0);
    puVar8[4] = (undefined8)(0);
    puVar8[7] = (undefined8)(0);
    puVar8[6] = (undefined8)(0);
    puVar8[9] = (undefined8)(0);
    puVar8[8] = (undefined8)(0);
    puVar8[0xb] = (undefined8)(0);
    puVar8[10] = (undefined8)(0);
    lVar10 = 0;
    do {
      lVar1 = lVar10 + 0x14;
      *(undefined8 *)((long)puVar8 + lVar10 + 0x68) = uVar6;
      *(undefined8 *)((long)puVar8 + lVar10 + 0x60) = uVar16;
      *(undefined2 *)((long)puVar8 + lVar10 + 0x70) = 0;
      lVar10 = lVar1;
    } while (lVar1 != 0x280);
    *(undefined1 *)(puVar8 + 0xe) = 1;
    *(undefined8 **)puVar7 = puVar8;
  }
  if (*(char *)((long)puVar8 + (long)(*(int *)(((unsigned char *)param_1) + 0x30d4) % 0x20) * 0x14 + 0x70) != '\0') {
    uVar13 = (uint)(*(float *)((long)puVar8 +
                              (long)(*(int *)(((unsigned char *)param_1) + 0x30d4) % 0x20) * 0x14 + 0x6c) *
                   (float)(byte)SVar4);
  }
  ss_Player_setAlpha(*(Player **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48),uVar13);
  uVar3 = *(uint *)(((unsigned char *)param_1) + 0x6c);
  ss_Player_setColor(*(Player **)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x48),uVar3 >> 0x10 & 0xff,uVar3 >> 8 & 0xff,
             uVar3 & 0xff);
  iVar12 = *(int *)(((unsigned char *)param_1) + 0x30d0);
  if (0 < iVar12) {
    lVar10 = 0;
    pSVar2 = (StInfoSSAE *)(((unsigned char *)param_1) + 0x8d8);
    this_00 = (FLabel *)(*(FLabel **)pSVar2);
    while( true ) {
      if (this_00 != (FLabel *)0x0) {
        FLabel_setAlpha(this_00,(int)(((float)(int)uVar13 / 255.0) * (float)(byte)((unsigned char *)pSVar2)[0x33]));
        iVar12 = *(int *)(((unsigned char *)param_1) + 0x30d0);
      }
      lVar10 = lVar10 + 1;
      pSVar2 = (StInfoSSAE *)(((unsigned char *)pSVar2) + 0x50);
      if (iVar12 <= lVar10) break;
      this_00 = (FLabel *)(*(FLabel **)pSVar2);
    }
  }
  plVar11 = (long *)(*(long **)(((unsigned char *)param_1) + 0x3100));
  if (plVar11 != (long *)0x0) {
    lift_icall((void *)(*plVar11 + 0x480), plVar11,uVar13);
  }
  if (*(long *)(lVar5 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_drawSprites(0x2e4e70UL, (void *)static_cast<void (*)(CSprSSBP *, StInfoSSAE *)>(&CSprSSBP_drawSprites));
