#include <type_traits>
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// setFrame @ 0x406a08

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_Player_setFrame(int, float) */

void __thiscall ss_Player_setFrame(Player *self,int param_1,float param_2)

{
  ushort *puVar1;
  long lVar2;
  long lVar3;
  bool bVar4;
  long lVar5;
  uint uVar6;
  unsigned char PVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  long lVar16;
  undefined *puVar17;
  bool bVar18;
  bool bVar19;
  ulong uVar20;
  undefined8 *puVar21;
  GLProgram *pGVar22;
  Ref *this_00;
  float fVar23;
  float fVar24;
  float fVar25;
  short sVar26;
  undefined4 uVar27;
  float fVar28;
  int iVar29;
  undefined4 uVar30;
  uint uVar31;
  float *pfVar32;
  long lVar33;
  float *pfVar34;
  int iVar35;
  uint uVar36;
  int iVar37;
  uint uVar38;
  int iVar39;
  long lVar40;
  float fVar41;
  long lVar42;
  short *psVar43;
  long lVar44;
  Node *pNVar45;
  long lVar46;
  float *pfVar47;
  long lVar48;
  CustomSprite *this_01;
  ulong uVar49;
  float fVar50;
  float fVar51;
  undefined8 uVar52;
  float fVar53;
  float fVar54;
  float fVar55;
  float fVar56;
  float fVar57;
  float fVar58;
  float fVar59;
  float fVar60;
  float fVar61;
  float fVar62;
  float fVar63;
  float fVar64;
  float fVar65;
  float local_320;
  float local_318;
  float local_314;
  float local_30c;
  float local_308;
  float local_300;
  float local_2fc;
  float local_2f8;
  float local_2f4;
  float local_2f0;
  float local_2ec;
  long *local_2e8;
  float local_2cc;
  float local_2c8;
  float local_2c4;
  ulong local_2b0;
  undefined8 local_2a0;
  alignas(16) unsigned char lift_frame_288[0x108];  /* NOTE: hand-fixed: widened to cover the State tail (local_1c0..local_190) */
  float &local_288 = *(float *)(lift_frame_288 + 0x0);
  float &local_284 = *(float *)(lift_frame_288 + 0x4);
  unsigned char (&aVStack_280)[0x18] = *(unsigned char (*)[0x18])(lift_frame_288 + 0x8);
  unsigned char (&aVStack_268)[0x18] = *(unsigned char (*)[0x18])(lift_frame_288 + 0x20);
  unsigned char (&aVStack_250)[0x18] = *(unsigned char (*)[0x18])(lift_frame_288 + 0x38);
  unsigned char (&aVStack_238)[0x18] = *(unsigned char (*)[0x18])(lift_frame_288 + 0x50);
  undefined8 &local_220 = *(undefined8 *)(lift_frame_288 + 0x68);
  undefined8 &uStack_218 = *(undefined8 *)(lift_frame_288 + 0x70);
  undefined8 &local_210 = *(undefined8 *)(lift_frame_288 + 0x78);
  undefined8 &local_208 = *(undefined8 *)(lift_frame_288 + 0x80);
  undefined8 &local_200 = *(undefined8 *)(lift_frame_288 + 0x88);
  ulong &local_1f8 = *(ulong *)(lift_frame_288 + 0x90);
  uint &local_1f0 = *(uint *)(lift_frame_288 + 0x98);
  undefined8 &local_1ec = *(undefined8 *)(lift_frame_288 + 0x9c);
  undefined8 &uStack_1e4 = *(undefined8 *)(lift_frame_288 + 0xa4);
  undefined8 &local_1dc = *(undefined8 *)(lift_frame_288 + 0xac);
  float &local_1d4 = *(float *)(lift_frame_288 + 0xb4);
  float &local_1d0 = *(float *)(lift_frame_288 + 0xb8);
  undefined4 &uStack_1cc = *(undefined4 *)(lift_frame_288 + 0xbc);
  undefined4 &uStack_1c8 = *(undefined4 *)(lift_frame_288 + 0xc0);
  undefined1 &local_1c4 = *(undefined1 *)(lift_frame_288 + 0xc4);
  undefined1 &local_1c3 = *(undefined1 *)(lift_frame_288 + 0xc5);
  undefined1 &local_1c2 = *(undefined1 *)(lift_frame_288 + 0xc6);
  undefined8 &local_1c0 = *(undefined8 *)(lift_frame_288 + 0xc8);
  undefined8 &uStack_1b8 = *(undefined8 *)(lift_frame_288 + 0xd0);
  undefined8 &local_1b0 = *(undefined8 *)(lift_frame_288 + 0xd8);
  undefined8 &local_1a8 = *(undefined8 *)(lift_frame_288 + 0xe0);
  undefined8 &local_1a0 = *(undefined8 *)(lift_frame_288 + 0xe8);
  undefined8 &uStack_198 = *(undefined8 *)(lift_frame_288 + 0xf0);
  float &local_190 = *(float *)(lift_frame_288 + 0xf8);
  alignas(16) unsigned char lift_frame_180[0xc0];
  undefined8 &local_180 = *(undefined8 *)(lift_frame_180 + 0x0);
  undefined8 &uStack_178 = *(undefined8 *)(lift_frame_180 + 0x8);
  undefined8 &uStack_170 = *(undefined8 *)(lift_frame_180 + 0x10);
  undefined8 &uStack_168 = *(undefined8 *)(lift_frame_180 + 0x18);
  undefined8 &local_160 = *(undefined8 *)(lift_frame_180 + 0x20);
  undefined8 &uStack_158 = *(undefined8 *)(lift_frame_180 + 0x28);
  undefined8 &uStack_150 = *(undefined8 *)(lift_frame_180 + 0x30);
  undefined8 &uStack_148 = *(undefined8 *)(lift_frame_180 + 0x38);
  unsigned char (&aVStack_140)[0x40] = *(unsigned char (*)[0x40])(lift_frame_180 + 0x40);
  undefined8 &local_100 = *(undefined8 *)(lift_frame_180 + 0x80);
  undefined8 &uStack_f8 = *(undefined8 *)(lift_frame_180 + 0x88);
  undefined8 &uStack_f0 = *(undefined8 *)(lift_frame_180 + 0x90);
  undefined8 &uStack_e8 = *(undefined8 *)(lift_frame_180 + 0x98);
  undefined8 &local_e0 = *(undefined8 *)(lift_frame_180 + 0xa0);
  undefined8 &uStack_d8 = *(undefined8 *)(lift_frame_180 + 0xa8);
  undefined8 &uStack_d0 = *(undefined8 *)(lift_frame_180 + 0xb0);
  undefined8 &uStack_c8 = *(undefined8 *)(lift_frame_180 + 0xb8);
  long local_b8;
  
  lVar16 = tpidr_el0;
  local_b8 = *(long *)(lVar16 + 0x28);
  if ((*(long *)(((unsigned char *)self) + 0x518) != 0) && (*(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8) != 0)) {
    lVar42 = **(long **)(((unsigned char *)self) + 0x520);
    uVar20 = (decltype(uVar20))cocos2d_Sprite_isFlippedX((Sprite *)self);
    fVar50 = -1.0;
    if ((uVar20 & 1) == 0) {
      fVar50 = 1.0;
    }
    uVar20 = (decltype(uVar20))cocos2d_Sprite_isFlippedY((Sprite *)self);
    fVar51 = -1.0;
    if ((uVar20 & 1) == 0) {
      fVar51 = 1.0;
    }
    if (*(float *)(lVar42 + 0x568) != fVar50) {
      *(float *)(lVar42 + 0x568) = fVar50;
      *(undefined1 *)(lVar42 + 0x5d4) = 1;
    }
    if (*(float *)(lVar42 + 0x56c) != fVar51) {
      *(float *)(lVar42 + 0x56c) = fVar51;
      *(undefined1 *)(lVar42 + 0x5d4) = 1;
    }
    local_1f8 = NEON_fmov(0x3f800000,4);
    lVar42 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30);
    lVar5 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x38);
    lVar44 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
    iVar39 = *(int *)(lVar42 + 4);
    lVar46 = (long)*(int *)(lVar5 + 4);
    iVar12 = *(int *)(lVar44 + *(int *)(lVar42 + 8) + (long)param_1 * 4);
    local_200 = 0;
    uStack_218 = 0;
    local_220 = 0;
    local_208 = 0;
    local_210 = 0;
    local_1f0 = 0xff;
    local_1dc = 0x3f80000000000000;
    uStack_1e4 = (std::remove_reference_t<decltype(uStack_1e4)>)lift_load(&_UNK_009c93a8, 0, 8);
    local_1ec = (std::remove_reference_t<decltype(local_1ec)>)lift_load(&_DAT_009c93a0, 0, 8);
    local_1d4 = 1.0;
    local_1d0 = 0.0;
    uStack_1cc = 0;
    uStack_1c8 = 0;
    local_1c4 = 0;
    local_1c3 = 0;
    local_1c2 = 0;
    uStack_1b8 = 0;
    local_1c0 = 0;
    local_1a8 = 0;
    local_1b0 = 0;
    uStack_198 = 0;
    local_1a0 = 0;
    local_190 = 0.0;
    cocos2d_V3F_C4B_T2F_Quad_V3F_C4B_T2F_Quad((V3F_C4B_T2F_Quad *)aVStack_280);
    if (0 < *(short *)(lVar5 + 0xc)) {
      lVar2 = lVar44 + lVar46;
      lVar3 = lVar44 + iVar39;
      pfVar32 = (float *)(lVar44 + iVar12);
      lVar42 = 0;
      do {
        uVar11 = *(ushort *)pfVar32;
        lVar40 = (long)(short)uVar11;
        uVar8 = *(ushort *)((long)pfVar32 + 2);
        uVar9 = *(ushort *)(pfVar32 + 1);
        uVar27 = *(undefined4 *)((long)pfVar32 + 2);
        bVar18 = (uVar8 & 8) != 0;
        pfVar34 = (float *)(lVar3 + lVar40 * 0x7c + 8);
        if (bVar18) {
          pfVar34 = (float *)((long)pfVar32 + 6);
        }
        pfVar47 = (float *)((long)pfVar32 + 6);
        if (bVar18) {
          pfVar47 = (float *)(pfVar32 + 2);
        }
        if ((uVar8 >> 4 & 1) == 0) {
          fVar50 = *(float *)(lVar3 + lVar40 * 0x7c + 0xc);
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 5 & 1) == 0) goto LAB_00406c50;
LAB_00406bec:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar51 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 6 & 1) == 0) goto LAB_00406c5c;
LAB_00406bf4:
          pfVar47 = (float *)(pfVar32 + 1);
          local_320 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 7 & 1) == 0) goto LAB_00406c68;
LAB_00406bfc:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar58 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 8 & 1) == 0) goto LAB_00406c74;
LAB_00406c04:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar59 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 9 & 1) == 0) goto LAB_00406c84;
LAB_00406c10:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar64 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 10 & 1) == 0) goto LAB_00406c90;
LAB_00406c18:
          pfVar47 = (float *)(pfVar32 + 1);
          local_318 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 0xb & 1) == 0) goto LAB_00406ca0;
LAB_00406c24:
          pfVar47 = (float *)(pfVar32 + 1);
          local_314 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 0xc & 1) == 0) goto LAB_00406cb0;
LAB_00406c30:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar53 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar8 >> 0xd & 1) == 0) goto LAB_00406cc0;
LAB_00406c3c:
          fVar54 = *pfVar32;
          pfVar32 = (float *)(pfVar32 + 1);
        }
        else {
          pfVar32 = (float *)(pfVar47 + 1);
          fVar50 = *pfVar47;
          if ((uVar8 >> 5 & 1) != 0) goto LAB_00406bec;
LAB_00406c50:
          fVar51 = *(float *)(lVar3 + lVar40 * 0x7c + 0x10);
          if ((uVar8 >> 6 & 1) != 0) goto LAB_00406bf4;
LAB_00406c5c:
          local_320 = *(float *)(lVar3 + lVar40 * 0x7c + 0x14);
          if ((uVar8 >> 7 & 1) != 0) goto LAB_00406bfc;
LAB_00406c68:
          fVar58 = *(float *)(lVar3 + lVar40 * 0x7c + 0x18);
          if ((uVar8 >> 8 & 1) != 0) goto LAB_00406c04;
LAB_00406c74:
          fVar59 = *(float *)(lVar3 + lVar40 * 0x7c + 0x1c);
          if ((uVar8 >> 9 & 1) != 0) goto LAB_00406c10;
LAB_00406c84:
          fVar64 = *(float *)(lVar3 + lVar40 * 0x7c + 0x20);
          if ((uVar8 >> 10 & 1) != 0) goto LAB_00406c18;
LAB_00406c90:
          local_318 = *(float *)(lVar3 + lVar40 * 0x7c + 0x24);
          if ((uVar8 >> 0xb & 1) != 0) goto LAB_00406c24;
LAB_00406ca0:
          local_314 = *(float *)(lVar3 + lVar40 * 0x7c + 0x28);
          if ((uVar8 >> 0xc & 1) != 0) goto LAB_00406c30;
LAB_00406cb0:
          fVar53 = *(float *)(lVar3 + lVar40 * 0x7c + 0x2c);
          if ((uVar8 >> 0xd & 1) != 0) goto LAB_00406c3c;
LAB_00406cc0:
          fVar54 = *(float *)(lVar3 + lVar40 * 0x7c + 0x30);
        }
        bVar18 = (uVar8 & 0x4000) != 0;
        pfVar47 = (float *)(lVar3 + lVar40 * 0x7c + 10);
        if (bVar18) {
          pfVar47 = (float *)(pfVar32);
        }
        uVar10 = *(ushort *)pfVar47;
        if (bVar18) {
          pfVar32 = (float *)((long)pfVar32 + 2);
        }
        if ((uVar9 >> 1 & 1) == 0) {
          local_30c = *(float *)(lVar3 + lVar40 * 0x7c + 0x34);
          pfVar47 = (float *)(pfVar32);
          if ((uVar9 >> 2 & 1) == 0) goto LAB_00406cfc;
LAB_00406d94:
          pfVar47 = (float *)(pfVar32 + 1);
          local_308 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 3 & 1) == 0) goto LAB_00406d0c;
LAB_00406da0:
          pfVar32 = (float *)(pfVar47 + 1);
          fVar60 = *pfVar47;
          pfVar47 = (float *)(pfVar32);
          if ((uVar9 >> 4 & 1) == 0) goto LAB_00406d18;
LAB_00406da8:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar61 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 5 & 1) == 0) goto LAB_00406d24;
LAB_00406db0:
          pfVar32 = (float *)(pfVar47 + 1);
          local_2f8 = *pfVar47;
          pfVar47 = (float *)(pfVar32);
          if ((uVar9 >> 6 & 1) == 0) goto LAB_00406d34;
LAB_00406dbc:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar63 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 7 & 1) == 0) goto LAB_00406d40;
LAB_00406dc4:
          pfVar32 = (float *)(pfVar47 + 1);
          local_2fc = *pfVar47;
          if ((uVar9 >> 8 & 1) != 0) goto LAB_00406d50;
LAB_00406dd0:
          fVar62 = *(float *)(lVar3 + lVar40 * 0x7c + 0x50);
          if ((uVar9 >> 9 & 1) != 0) goto LAB_00406d58;
LAB_00406ddc:
          lVar33 = lVar3 + lVar40 * 0x7c;
          local_2f4 = *(float *)(lVar33 + 0x54);
          fVar41 = *(float *)(lVar33 + 0x58);
          local_2f0 = *(float *)(lVar33 + 100);
          local_2ec = *(float *)(lVar33 + 0x5c);
          local_300 = *(float *)(lVar33 + 0x60);
          fVar28 = *(float *)(lVar33 + 0x68);
        }
        else {
          pfVar47 = (float *)(pfVar32 + 1);
          local_30c = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 2 & 1) != 0) goto LAB_00406d94;
LAB_00406cfc:
          local_308 = *(float *)(lVar3 + lVar40 * 0x7c + 0x38);
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 3 & 1) != 0) goto LAB_00406da0;
LAB_00406d0c:
          fVar60 = *(float *)(lVar3 + lVar40 * 0x7c + 0x3c);
          pfVar47 = (float *)(pfVar32);
          if ((uVar9 >> 4 & 1) != 0) goto LAB_00406da8;
LAB_00406d18:
          fVar61 = *(float *)(lVar3 + lVar40 * 0x7c + 0x40);
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 5 & 1) != 0) goto LAB_00406db0;
LAB_00406d24:
          local_2f8 = *(float *)(lVar3 + lVar40 * 0x7c + 0x44);
          pfVar47 = (float *)(pfVar32);
          if ((uVar9 >> 6 & 1) != 0) goto LAB_00406dbc;
LAB_00406d34:
          fVar63 = *(float *)(lVar3 + lVar40 * 0x7c + 0x48);
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 7 & 1) != 0) goto LAB_00406dc4;
LAB_00406d40:
          local_2fc = *(float *)(lVar3 + lVar40 * 0x7c + 0x4c);
          if ((uVar9 >> 8 & 1) == 0) goto LAB_00406dd0;
LAB_00406d50:
          pfVar47 = (float *)(pfVar32 + 1);
          fVar62 = *pfVar32;
          pfVar32 = (float *)(pfVar47);
          if ((uVar9 >> 9 & 1) == 0) goto LAB_00406ddc;
LAB_00406d58:
          local_2f4 = *pfVar32;
          fVar41 = pfVar32[1];
          local_2f0 = pfVar32[4];
          local_2ec = pfVar32[2];
          local_300 = pfVar32[3];
          fVar28 = pfVar32[5];
          pfVar32 = (float *)(pfVar32 + 6);
        }
        if ((uVar9 >> 10 & 1) == 0) {
          lVar33 = lVar3 + lVar40 * 0x7c;
          fVar23 = *(float *)(lVar33 + 0x6c);
          fVar24 = *(float *)(lVar33 + 0x70);
          fVar65 = *(float *)(lVar33 + 0x74);
          fVar25 = *(float *)(lVar33 + 0x78);
        }
        else {
          fVar23 = *pfVar32;
          fVar24 = pfVar32[1];
          fVar65 = pfVar32[2];
          fVar25 = pfVar32[3];
          pfVar32 = (float *)(pfVar32 + 4);
        }
        PVar7 = ((unsigned char *)self)[lVar42 + 0x560];
        iVar39 = (int)(short)*(ushort *)pfVar34;
        if (*(int *)(((unsigned char *)self) + lVar42 * 4 + 0x760) != -1) {
          iVar39 = *(int *)(((unsigned char *)self) + lVar42 * 4 + 0x760);
        }
        local_2a0 = CONCAT44(fVar51,fVar50);
        *(int *)(((unsigned char *)self) + lVar42 * 4 + 0xf60) = (int)(short)uVar11;
        if (((short)uVar11 == 0) && (*(long *)(((unsigned char *)self) + 0x1798) != 0)) {
          local_2a0 = CONCAT44(fVar51 + lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x17a0))) *
                                        (lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x17a8))) +
                                        0.5),
                               fVar50 + lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x17a0)) *
                                        (lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x17a8)) + 0.5));
        }
        iVar12 = *(int *)(((unsigned char *)self) + 0x1760);
        if (iVar39 < 0) {
          fVar50 = -0.0;
          bVar18 = false;
          local_2e8 = (long *)0x0;
        }
        else {
          uVar49 = (ulong)iVar39;
          lVar48 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 0x20);
          lVar33 = *(long *)(lVar48 + 0x30);
          uVar20 = *(long *)(lVar48 + 0x38) - lVar33 >> 3;
          if (uVar20 <= uVar49) {
                    /* try { // try from 00406f00 to 00406f2b has its CatchHandler @ 0040871c */
            __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                                "jni/../../../Classes/SS5Player/SS5Player.cpp","getReference",0xb0);
            lVar33 = *(long *)(lVar48 + 0x30);
            uVar20 = *(long *)(lVar48 + 0x38) - lVar33 >> 3;
          }
          if (uVar20 <= uVar49) {
                    /* try { // try from 004086c4 to 004086cb has its CatchHandler @ 004086d0 */
                    /* WARNING: Subroutine does not return */
            FUN_003ea158("vector");
          }
          local_2e8 = (long *)(*(long **)(lVar33 + uVar49 * 8));
          if (local_2e8 == (long *)0x0) {
            fVar50 = -0.0;
            bVar18 = false;
            local_2e8 = (long *)0x0;
          }
          else {
            fVar51 = *(float *)(*local_2e8 + 0x14);
            fVar55 = *(float *)(*local_2e8 + 0x18);
            fVar50 = -fVar51;
            if ((uVar8 & 2) == 0) {
              fVar50 = fVar51;
            }
            fVar58 = fVar58 + fVar50;
            fVar50 = -fVar55;
            if ((uVar8 & 4) == 0) {
              fVar50 = fVar55;
            }
            bVar18 = true;
          }
        }
        local_2c4 = -fVar64;
        local_2c8 = -local_318;
        local_2cc = -local_314;
        uVar6 = (int)(iVar12 * (uint)uVar10) / 0xff;
        fVar50 = (fVar50 - fVar59) + 0.5;
        lVar33 = *(long *)(((unsigned char *)self) + 0x17b0);
        bVar4 = (uVar8 & 1) == 0 && PVar7 != (unsigned char)0x0;
        local_2b0 = CONCAT44(fVar54,fVar53);
        if (((lVar33 != 0) && (lVar40 <= *(long *)(lVar33 + 0x528) - *(long *)(lVar33 + 0x520) >> 3)
            ) && (lVar33 = *(long *)(*(long *)(lVar33 + 0x520) + lVar40 * 8), lVar33 != 0)) {
          iVar37 = (int)(fVar64 * -10.0) % 0xe10;
          iVar35 = iVar37 + 0xe10;
          if (-1 < iVar37) {
            iVar35 = iVar37;
          }
          iVar29 = (int)(*(float *)(lVar33 + 0x70c) * 10.0) % 0xe10;
          iVar37 = iVar29 + 0xe10;
          if (-1 < iVar29) {
            iVar37 = iVar29;
          }
          iVar13 = iVar35 - iVar37;
          iVar29 = iVar13 + 0xe10;
          if (-1 < iVar13) {
            iVar29 = iVar13;
          }
          fVar51 = *(float *)(((unsigned char *)self) + 0x17b8) / *(float *)(((unsigned char *)self) + 0x17bc);
          if (iVar29 != 0) {
            if (iVar29 < 0x709) {
              fVar59 = fVar51 * (float)iVar29 + (float)iVar37;
            }
            else {
              fVar59 = (float)iVar37 - fVar51 * (float)(0xe10 - iVar29);
            }
            iVar35 = (int)fVar59;
          }
          iVar29 = (int)(local_318 * -10.0) % 0xe10;
          iVar37 = iVar29 + 0xe10;
          if (-1 < iVar29) {
            iVar37 = iVar29;
          }
          iVar13 = (int)(*(float *)(lVar33 + 0x710) * 10.0) % 0xe10;
          iVar29 = iVar13 + 0xe10;
          if (-1 < iVar13) {
            iVar29 = iVar13;
          }
          iVar14 = iVar37 - iVar29;
          fVar59 = lift_f32lo(*(undefined8 *)(lVar33 + 0x6f8));
          fVar64 = lift_f32hi((uint64_t)(*(undefined8 *)(lVar33 + 0x6f8)));
          iVar13 = iVar14 + 0xe10;
          if (-1 < iVar14) {
            iVar13 = iVar14;
          }
          fVar55 = lift_f32lo(*(undefined8 *)(lVar33 + 0x718));
          fVar56 = lift_f32hi((uint64_t)(*(undefined8 *)(lVar33 + 0x718)));
          if (iVar13 != 0) {
            if (iVar13 < 0x709) {
              fVar57 = fVar51 * (float)iVar13 + (float)iVar29;
            }
            else {
              fVar57 = (float)iVar29 - fVar51 * (float)(0xe10 - iVar13);
            }
            iVar37 = (int)fVar57;
          }
          iVar13 = (int)(local_314 * -10.0) % 0xe10;
          iVar29 = iVar13 + 0xe10;
          if (-1 < iVar13) {
            iVar29 = iVar13;
          }
          iVar14 = (int)(*(float *)(lVar33 + 0x714) * 10.0) % 0xe10;
          iVar13 = iVar14 + 0xe10;
          if (-1 < iVar14) {
            iVar13 = iVar14;
          }
          iVar15 = iVar29 - iVar13;
          iVar14 = iVar15 + 0xe10;
          if (-1 < iVar15) {
            iVar14 = iVar15;
          }
          if (iVar14 != 0) {
            if (iVar14 < 0x709) {
              fVar57 = fVar51 * (float)iVar14 + (float)iVar13;
            }
            else {
              fVar57 = (float)iVar13 - fVar51 * (float)(0xe10 - iVar14);
            }
            iVar29 = (int)fVar57;
          }
          local_2a0 = CONCAT44(fVar64 + (lift_f32hi((uint64_t)(local_2a0)) - fVar64) * fVar51,
                               fVar59 + (lift_f32lo((uint64_t)(local_2a0)) - fVar59) * fVar51);
          local_2b0 = CONCAT44(fVar56 + (fVar54 - fVar56) * fVar51,
                               fVar55 + (fVar53 - fVar55) * fVar51);
          local_2c4 = (float)iVar35 / 10.0;
          local_2c8 = (float)iVar37 / 10.0;
          local_2cc = (float)iVar29 / 10.0;
        }
        uStack_218 = local_2a0;
        local_1c3 = (undefined1)((uVar8 & 4) >> 2);
        local_220 = CONCAT44(iVar39,uVar27);
        local_210 = CONCAT44(fVar58 + 0.5,local_320);
        local_208 = CONCAT44(local_2c4,fVar50);
        local_200 = CONCAT44(local_2cc,local_2c8);
        uStack_1e4 = CONCAT44(fVar61,fVar60);
        local_1f8 = local_2b0;
        local_1c4 = (undefined1)((uVar8 & 2) >> 1);
        local_1ec = CONCAT44(local_308,local_30c);
        local_1dc = CONCAT44(fVar63,local_2f8);
        local_1d4 = local_2fc;
        local_1c0 = *(undefined8 *)(((unsigned char *)self) + 0x1764);
        local_1a8 = CONCAT44(local_2f0,local_300);
        uStack_198 = CONCAT44(fVar65,fVar24);
        uStack_1b8 = CONCAT44(local_2f4,*(undefined4 *)(((unsigned char *)self) + 0x176c));
        local_1b0 = CONCAT44(local_2ec,fVar41);
        local_1a0 = CONCAT44(fVar23,fVar28);
        this_01 = (CustomSprite *)(*(CustomSprite **)(*(long *)(((unsigned char *)self) + 0x520) + lVar40 * 8));
                    /* try { // try from 00407414 to 00407483 has its CatchHandler @ 00408790 */
        local_1f0 = uVar6;
        local_1d0 = fVar62;
        local_1c2 = bVar4;
        local_190 = fVar25;
        CustomSprite_setState(this_01,(State *)&local_220);
        *(undefined8 *)(((unsigned char *)this_01) + 0x748) = *(undefined8 *)(((unsigned char *)this_01) + 0x598);
        *(undefined8 *)(((unsigned char *)this_01) + 0x740) = *(undefined8 *)(((unsigned char *)this_01) + 0x590);
        *(undefined8 *)(((unsigned char *)this_01) + 0x738) = *(undefined8 *)(((unsigned char *)this_01) + 0x588);
        *(undefined8 *)(((unsigned char *)this_01) + 0x730) = *(undefined8 *)(((unsigned char *)this_01) + 0x580);
        *(undefined8 *)(((unsigned char *)this_01) + 0x718) = *(undefined8 *)(((unsigned char *)this_01) + 0x568);
        *(undefined8 *)(((unsigned char *)this_01) + 0x710) = *(undefined8 *)(((unsigned char *)this_01) + 0x560);
        *(undefined8 *)(((unsigned char *)this_01) + 0x778) = *(undefined8 *)(((unsigned char *)this_01) + 0x5c8);
        *(undefined8 *)(((unsigned char *)this_01) + 0x770) = *(undefined8 *)(((unsigned char *)this_01) + 0x5c0);
        *(undefined8 *)(((unsigned char *)this_01) + 0x728) = *(undefined8 *)(((unsigned char *)this_01) + 0x578);
        *(undefined8 *)(((unsigned char *)this_01) + 0x720) = *(undefined8 *)(((unsigned char *)this_01) + 0x570);
        *(undefined8 *)(((unsigned char *)this_01) + 0x768) = *(undefined8 *)(((unsigned char *)this_01) + 0x5b8);
        *(undefined8 *)(((unsigned char *)this_01) + 0x760) = *(undefined8 *)(((unsigned char *)this_01) + 0x5b0);
        *(undefined8 *)(((unsigned char *)this_01) + 0x758) = *(undefined8 *)(((unsigned char *)this_01) + 0x5a8);
        *(undefined8 *)(((unsigned char *)this_01) + 0x750) = *(undefined8 *)(((unsigned char *)this_01) + 0x5a0);
        *(undefined4 *)(((unsigned char *)this_01) + 0x780) = *(undefined4 *)(((unsigned char *)this_01) + 0x5d0);
        *(undefined8 *)(((unsigned char *)this_01) + 0x6f8) = *(undefined8 *)(((unsigned char *)this_01) + 0x548);
        *(undefined8 *)(((unsigned char *)this_01) + 0x6f0) = *(undefined8 *)(((unsigned char *)this_01) + 0x540);
        *(undefined8 *)(((unsigned char *)this_01) + 0x708) = *(undefined8 *)(((unsigned char *)this_01) + 0x558);
        *(undefined8 *)(((unsigned char *)this_01) + 0x700) = *(undefined8 *)(((unsigned char *)this_01) + 0x550);
        lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x18), this_01,lVar42);
        local_100 = local_2a0;
                    /* try { // try from 00407494 to 0040749f has its CatchHandler @ 00408770 */
        lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x98), this_01,&local_100);
                    /* try { // try from 004074a4 to 004074b3 has its CatchHandler @ 00408778 */
        cocos2d_Vec3_Vec3((Vec3 *)aVStack_140,local_2c4,local_2c8,local_2cc);
                    /* try { // try from 004074c0 to 004074cb has its CatchHandler @ 00408780 */
        lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x180), this_01,aVStack_140);
        if (bVar18) {
          if (local_2e8[1] == 0) {
                    /* try { // try from 004075a8 to 004075af has its CatchHandler @ 004087b0 */
            /* NOTE: hand-fixed: setTexture(local_2e8[1]) (vtable +0x530; x1 = [local_2e8 + 8], disasm 0x3074d8-0x3074ec). */
            lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x530), this_01,(void *)local_2e8[1]);
                    /* try { // try from 004075b0 to 004075b7 has its CatchHandler @ 004086fc */
            cocos2d_Rect_Rect((Rect *)&local_100);
                    /* try { // try from 004075c0 to 004075cb has its CatchHandler @ 004086f8 */
            lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x540), this_01,&local_100);
          }
          else {
                    /* try { // try from 004074e8 to 00407507 has its CatchHandler @ 004087b0 */
            /* NOTE: hand-fixed: setTexture(local_2e8[1]) (vtable +0x530; x1 = [local_2e8 + 8], disasm 0x3074d8-0x3074ec). */
            lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x530), this_01,(void *)local_2e8[1]);
            lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x540), this_01,local_2e8 + 2);
            psVar43 = (short *)(lVar2 + lVar40 * 0x1c + 0xc);
            *(int *)(((unsigned char *)this_01) + 0x4f0) = (int)*psVar43;
                    /* try { // try from 00407528 to 0040755b has its CatchHandler @ 0040878c */
            puVar21 = (undefined8 *)lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x5b0), this_01);
            local_100 = *puVar21;
            if ((short)uVar8 < 0) {
              if (((unsigned char *)this_01)[0x4e0] != (unsigned char)0x1) {
                    /* try { // try from 004075d8 to 0040774f has its CatchHandler @ 0040878c */
                pGVar22 = (GLProgram *)CustomSprite_getCustomShaderProgram();
                bVar19 = pGVar22 == (GLProgram *)0x0;
                if (bVar19) {
                  pGVar22 = (GLProgram *)(*(GLProgram **)(((unsigned char *)this_01) + 0x4d8));
                  lVar33 = *(long *)(((unsigned char *)this_01) + 0x4f8);
                }
                else {
                  lVar33 = *(long *)(((unsigned char *)this_01) + 0x4f8);
                }
                if (lVar33 == 0) {
                  this_00 = (Ref *)cocos2d_GLProgramState_create(pGVar22);
                  *(Ref **)(((unsigned char *)this_01) + 0x4f8) = this_00;
                  cocos2d_Ref_retain(this_00);
                  lVar33 = *(long *)(((unsigned char *)this_01) + 0x4f8);
                }
                lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x300), this_01,lVar33);
                ((unsigned char *)this_01)[0x4e0] = (unsigned char)!bVar19;
              }
              cocos2d_Texture2D_hasPremultipliedAlpha((Texture2D *)local_2e8[1]);
              sVar26 = *psVar43;
              local_100 = (std::remove_reference_t<decltype(local_100)>)lift_load(&DAT_009c93d0, 0, 8);
              if (sVar26 == 1) {
                sVar26 = *psVar43;
                local_100 = (std::remove_reference_t<decltype(local_100)>)lift_load(&DAT_009c93d8, 0, 8);
              }
              if (sVar26 == 2) {
                local_100 = CONCAT44(1,(undefined4)local_100);
                sVar26 = *psVar43;
              }
              if (sVar26 == 3) {
LAB_00407730:
                local_100 = (std::remove_reference_t<decltype(local_100)>)lift_load(&DAT_009c93e0, 0, 8);
              }
            }
            else {
              if (((unsigned char *)this_01)[0x4e0] != (unsigned char)0x0) {
                lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x2f8), this_01,*(undefined8 *)(((unsigned char *)this_01) + 0x4d8));
                ((unsigned char *)this_01)[0x4e0] = (unsigned char)0x0;
              }
              sVar26 = *psVar43;
              if (sVar26 == 0) {
                uVar20 = (decltype(uVar20))cocos2d_Texture2D_hasPremultipliedAlpha((Texture2D *)local_2e8[1]);
                uVar27 = 0x302;
                if ((uVar20 & 1) != 0) {
                  uVar27 = 1;
                }
                local_100 = CONCAT44(0x303,uVar27);
                sVar26 = *psVar43;
              }
              if (sVar26 == 2) {
                uVar20 = (decltype(uVar20))cocos2d_Texture2D_hasPremultipliedAlpha((Texture2D *)local_2e8[1]);
                uVar27 = 0x302;
                if ((uVar20 & 1) != 0) {
                  uVar27 = 1;
                }
                local_100 = CONCAT44(1,uVar27);
              }
              sVar26 = *psVar43;
              if (sVar26 == 1) {
                uVar20 = (decltype(uVar20))cocos2d_Texture2D_hasPremultipliedAlpha((Texture2D *)local_2e8[1]);
                bVar19 = (uVar20 & 1) == 0;
                uVar27 = 0x306;
                if (bVar19) {
                  uVar27 = 0;
                }
                uVar30 = 0x303;
                if (bVar19) {
                  uVar30 = 0x300;
                }
                local_100 = CONCAT44(uVar30,uVar27);
                sVar26 = *psVar43;
              }
              if (sVar26 == 3) {
                uVar20 = (decltype(uVar20))cocos2d_Texture2D_hasPremultipliedAlpha((Texture2D *)local_2e8[1]);
                if ((uVar20 & 1) == 0) goto LAB_00407730;
                local_100 = (std::remove_reference_t<decltype(local_100)>)lift_load(&DAT_009c93e8, 0, 8);
              }
            }
            lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x5a8), this_01,&local_100);
          }
        }
        else {
                    /* try { // try from 0040757c to 00407587 has its CatchHandler @ 004087b0 */
          lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x530), this_01,0);
                    /* try { // try from 00407588 to 0040758f has its CatchHandler @ 00408730 */
          cocos2d_Rect_Rect((Rect *)&local_100);
                    /* try { // try from 00407598 to 004075a3 has its CatchHandler @ 0040872c */
          lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x540), this_01,&local_100);
        }
                    /* try { // try from 00407768 to 0040776f has its CatchHandler @ 004087b0 */
        lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x160), this_01,bVar4 && 0x1fc < iVar12 * (uint)uVar10 + 0xfe);
        local_100 = CONCAT44(1.0 - fVar50,fVar58 + 0.5);
                    /* try { // try from 00407780 to 0040778b has its CatchHandler @ 00408784 */
        lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x138), this_01,&local_100);
                    /* try { // try from 00407798 to 004077c7 has its CatchHandler @ 004087b0 */
        cocos2d_Sprite_setFlippedX((Sprite *)this_01,(uVar8 & 2) != 0);
        cocos2d_Sprite_setFlippedY((Sprite *)this_01,(uVar8 & 4) != 0);
        lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x480), this_01,uVar6);
        if (((unsigned char *)self)[0x558] != (unsigned char)0x0) {
                    /* try { // try from 004077d8 to 004077db has its CatchHandler @ 00408768 */
          lVar33 = (decltype(lVar33))cocos2d_Director_getInstance();
          uVar52 = *(undefined8 *)(((unsigned char *)this_01) + 0x414);
          fVar50 = *(float *)(lVar33 + 0x188);
          *(ulong *)(((unsigned char *)this_01) + 0x414) =
               CONCAT44(lift_f32hi((uint64_t)(uVar52)) / fVar50,lift_f32lo((uint64_t)(uVar52)) / fVar50);
          *(ulong *)(((unsigned char *)this_01) + 0x444) =
               CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)this_01) + 0x444))) / fVar50,
                        lift_f32lo(*(undefined8 *)(((unsigned char *)this_01) + 0x444)) / fVar50);
          *(ulong *)(((unsigned char *)this_01) + 0x42c) =
               CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)this_01) + 0x42c))) / fVar50,
                        lift_f32lo(*(undefined8 *)(((unsigned char *)this_01) + 0x42c)) / fVar50);
          *(ulong *)(((unsigned char *)this_01) + 0x45c) =
               CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)this_01) + 0x45c))) / fVar50,
                        lift_f32lo(*(undefined8 *)(((unsigned char *)this_01) + 0x45c)) / fVar50);
        }
        if ((uVar9 >> 1 & 1) != 0) {
          fVar50 = (*(float *)(((unsigned char *)this_01) + 0x434) - *(float *)(((unsigned char *)this_01) + 0x404)) * 0.5;
          if (fVar50 != 0.0) {
            fVar51 = *(float *)(((unsigned char *)this_01) + 0x404) + fVar50;
            fVar50 = fVar50 * ((local_30c * 0.5) / fVar50);
            fVar58 = fVar51 - fVar50;
            fVar51 = fVar51 + fVar50;
            *(float *)(((unsigned char *)this_01) + 0x41c) = fVar58;
            *(float *)(((unsigned char *)this_01) + 0x44c) = fVar51;
            *(float *)(((unsigned char *)this_01) + 0x404) = fVar58;
            *(float *)(((unsigned char *)this_01) + 0x434) = fVar51;
          }
        }
        if ((uVar9 >> 2 & 1) != 0) {
          fVar50 = (*(float *)(((unsigned char *)this_01) + 0x420) - *(float *)(((unsigned char *)this_01) + 0x408)) * 0.5;
          if (fVar50 != 0.0) {
            fVar51 = *(float *)(((unsigned char *)this_01) + 0x408) + fVar50;
            fVar50 = fVar50 * ((local_308 * 0.5) / fVar50);
            fVar58 = fVar51 - fVar50;
            fVar51 = fVar51 + fVar50;
            *(float *)(((unsigned char *)this_01) + 0x420) = fVar58;
            *(float *)(((unsigned char *)this_01) + 0x450) = fVar58;
            *(float *)(((unsigned char *)this_01) + 0x408) = fVar51;
            *(float *)(((unsigned char *)this_01) + 0x438) = fVar51;
          }
        }
                    /* try { // try from 004078b8 to 004078bf has its CatchHandler @ 0040876c */
        {
          /* NOTE: hand-fixed: setPosition(float, float) (vtable +0x90): x0 = sprite, s0/s1 = the two floats packed in
             local_2b0 (disasm 0x3078ac-0x3078bc). */
          float posX, posY;
          unsigned int lo = (unsigned int)local_2b0, hi = (unsigned int)(local_2b0 >> 0x20);
          memcpy(&posX, &lo, 4);
          memcpy(&posY, &hi, 4);
          lift_icall((void *)(*(long *)((unsigned char *)this_01) + 0x90), this_01,posX,posY);
        }
        if ((uVar9 & 1) != 0) {
          pfVar34 = (float *)((long)pfVar32 + 2);
          uVar11 = *(ushort *)pfVar32;
          if ((uVar11 & 1) != 0) {
            *(float *)(((unsigned char *)this_01) + 0x404) =
                 *(float *)(((unsigned char *)this_01) + 0x404) + (float)(int)(short)*(ushort *)((long)pfVar32 + 2);
            pfVar34 = (float *)((long)pfVar32 + 6);
            *(float *)(((unsigned char *)this_01) + 0x408) =
                 *(float *)(((unsigned char *)this_01) + 0x408) + (float)(int)(short)*(ushort *)(pfVar32 + 1);
          }
          if ((uVar11 >> 1 & 1) != 0) {
            *(float *)(((unsigned char *)this_01) + 0x434) =
                 *(float *)(((unsigned char *)this_01) + 0x434) + (float)(int)(short)*(ushort *)pfVar34;
            puVar1 = (ushort *)((long)pfVar34 + 2);
            pfVar34 = (float *)(pfVar34 + 1);
            *(float *)(((unsigned char *)this_01) + 0x438) = *(float *)(((unsigned char *)this_01) + 0x438) + (float)(int)(short)*puVar1;
          }
          pfVar32 = (float *)(pfVar34);
          if ((uVar11 >> 2 & 1) != 0) {
            *(float *)(((unsigned char *)this_01) + 0x41c) =
                 *(float *)(((unsigned char *)this_01) + 0x41c) + (float)(int)(short)*(ushort *)pfVar34;
            *(float *)(((unsigned char *)this_01) + 0x420) =
                 *(float *)(((unsigned char *)this_01) + 0x420) + (float)(int)(short)*(ushort *)((long)pfVar34 + 2);
            pfVar32 = (float *)(pfVar34 + 1);
          }
          if ((uVar11 >> 3 & 1) != 0) {
            *(float *)(((unsigned char *)this_01) + 0x44c) =
                 *(float *)(((unsigned char *)this_01) + 0x44c) + (float)(int)(short)*(ushort *)pfVar32;
            puVar1 = (ushort *)((long)pfVar32 + 2);
            pfVar32 = (float *)(pfVar32 + 1);
            *(float *)(((unsigned char *)this_01) + 0x450) = *(float *)(((unsigned char *)this_01) + 0x450) + (float)(int)(short)*puVar1;
          }
        }
                    /* try { // try from 00407984 to 004079b7 has its CatchHandler @ 00408788 */
        cocos2d_Color4B_Color4B((Color4B *)&local_100,0xff,0xff,0xff,(uchar)uVar6);
        *(undefined4 *)(((unsigned char *)this_01) + 0x4e8) = 0;
        if ((bVar18) && ((Texture2D *)local_2e8[1] != (Texture2D *)0x0)) {
          uVar20 = (decltype(uVar20))cocos2d_Texture2D_hasPremultipliedAlpha((Texture2D *)local_2e8[1]);
          uVar52 = local_100;
          if ((uVar20 & 1) == 0) {
            iVar39 = *(int *)(((unsigned char *)self) + 0x1774) * (uint)(byte)(*(uint8_t *)((char *)&local_100 + 0));
            (*(uint16_t *)((char *)&local_100 + 0)) =
                 CONCAT11((char)((ulong)((long)(int)(*(int *)(((unsigned char *)self) + 0x1778) * (uint)(*(uint8_t *)((char *)&local_100 + 1))
                                                    ) * 0x80808081) >> 0x27) -
                          (char)((int)(*(int *)(((unsigned char *)self) + 0x1778) * (uint)(*(uint8_t *)((char *)&local_100 + 1))) >> 0x1f),
                          (char)((ulong)((long)iVar39 * 0x80808081) >> 0x27) -
                          (char)(iVar39 >> 0x1f));
            lift_store_n(&local_100, 0, 3, (uint64_t)(CONCAT12((char)((ulong)((long)(int)(*(int *)(((unsigned char *)self) + 0x177c) * (uint)(*(uint8_t *)((char *)&local_100 + 2))
                                                    ) * 0x80808081) >> 0x27) -
                          (char)((int)(*(int *)(((unsigned char *)self) + 0x177c) * (uint)(*(uint8_t *)((char *)&local_100 + 2))) >> 0x1f),
                          (undefined2)local_100)));
          }
          else {
            uVar38 = uVar6 & 0xff;
            iVar39 = uVar38 * (byte)(*(uint8_t *)((char *)&local_100 + 0)) * *(int *)(((unsigned char *)self) + 0x1774);
            iVar12 = uVar38 * (*(uint8_t *)((char *)&local_100 + 1)) * *(int *)(((unsigned char *)self) + 0x1778);
            (*(uint16_t *)((char *)&local_100 + 0)) =
                 CONCAT11((char)((ulong)((long)iVar12 * 0x81018203) >> 0x2f) -
                          (char)(iVar12 >> 0x1f),
                          (char)((ulong)((long)iVar39 * 0x81018203) >> 0x2f) -
                          (char)(iVar39 >> 0x1f));
            iVar39 = uVar38 * (*(uint8_t *)((char *)&local_100 + 2)) * *(int *)(((unsigned char *)self) + 0x177c);
            lift_store_n(&local_100, 0, 3, (uint64_t)(CONCAT12((char)((ulong)((long)iVar39 * 0x81018203) >> 0x2f) -
                          (char)(iVar39 >> 0x1f),(undefined2)local_100)));
            if (*(short *)(lVar2 + lVar40 * 0x1c + 0xc) == 2) {
              (*(uint32_t *)((char *)&local_100 + 4)) = SUB84(uVar52,4);
              (*(uint32_t *)((char *)&local_100 + 0)) = CONCAT13(0xff,(undefined3)local_100);
            }
            *(undefined4 *)(((unsigned char *)this_01) + 0x4e8) = 1;
          }
        }
        *(undefined4 *)(((unsigned char *)this_01) + 0x458) = (undefined4)local_100;
        *(undefined4 *)(((unsigned char *)this_01) + 0x428) = (undefined4)local_100;
        *(undefined4 *)(((unsigned char *)this_01) + 0x440) = (undefined4)local_100;
        *(undefined4 *)(((unsigned char *)this_01) + 0x410) = (undefined4)local_100;
        if ((short)uVar8 < 0) {
          uVar11 = *(ushort *)pfVar32;
          *(uint *)(((unsigned char *)this_01) + 0x4ec) = uVar11 & 0xff;
          if ((uVar11 >> 0xc & 1) != 0) {
            (*(uint16_t *)((char *)&local_100 + 0)) =
                 CONCAT11((char)(*(ushort *)((long)pfVar32 + 6) >> 8),*(undefined1 *)(pfVar32 + 2));
            lift_store_n(&local_100, 0, 3, (uint64_t)(CONCAT12((char)*(ushort *)((long)pfVar32 + 6),(undefined2)local_100)));
            (*(uint32_t *)((char *)&local_100 + 0)) =
                 CONCAT13((char)(int)(*(float *)((long)pfVar32 + 2) * 255.0),(undefined3)local_100);
            pfVar32 = (float *)((long)pfVar32 + 10);
            *(undefined4 *)(((unsigned char *)this_01) + 0x458) = (undefined4)local_100;
            *(undefined4 *)(((unsigned char *)this_01) + 0x428) = (undefined4)local_100;
            *(undefined4 *)(((unsigned char *)this_01) + 0x440) = (undefined4)local_100;
            *(undefined4 *)(((unsigned char *)this_01) + 0x410) = (undefined4)local_100;
            goto joined_r0x00408094;
          }
          pfVar34 = (float *)((long)pfVar32 + 2);
          uVar52 = local_100;
          if ((uVar11 >> 8 & 1) != 0) {
            (*(uint16_t *)((char *)&local_100 + 0)) =
                 CONCAT11((char)(*(ushort *)((long)pfVar32 + 6) >> 8),*(undefined1 *)(pfVar32 + 2));
            lift_store_n(&local_100, 0, 3, (uint64_t)(CONCAT12((char)*(ushort *)((long)pfVar32 + 6),(undefined2)local_100)));
            (*(uint32_t *)((char *)&local_100 + 0)) =
                 CONCAT13((char)(int)(*(float *)((long)pfVar32 + 2) * 255.0),(undefined3)local_100);
            *(undefined4 *)(((unsigned char *)this_01) + 0x410) = (undefined4)local_100;
            pfVar34 = (float *)((long)pfVar32 + 10);
            uVar52 = local_100;
          }
          pfVar32 = (float *)(pfVar34);
          if ((uVar11 >> 9 & 1) != 0) {
            (*(uint16_t *)((char *)&local_100 + 0)) =
                 CONCAT11((char)(*(ushort *)(pfVar32 + 1) >> 8),*(undefined1 *)((long)pfVar32 + 6));
            lift_store_n(&local_100, 0, 3, (uint64_t)(CONCAT12((char)*(ushort *)(pfVar32 + 1),(undefined2)local_100)));
            (*(uint32_t *)((char *)&local_100 + 4)) = (undefined4)((ulong)uVar52 >> 0x20);
            (*(uint32_t *)((char *)&local_100 + 0)) = CONCAT13((char)(int)(*pfVar32 * 255.0),(undefined3)local_100);
            *(undefined4 *)(((unsigned char *)this_01) + 0x440) = (undefined4)local_100;
            pfVar32 = (float *)(pfVar32 + 2);
            uVar52 = local_100;
          }
          if ((uVar11 >> 10 & 1) != 0) {
            (*(uint16_t *)((char *)&local_100 + 0)) =
                 CONCAT11((char)(*(ushort *)(pfVar32 + 1) >> 8),*(undefined1 *)((long)pfVar32 + 6));
            lift_store_n(&local_100, 0, 3, (uint64_t)(CONCAT12((char)*(ushort *)(pfVar32 + 1),(undefined2)local_100)));
            (*(uint32_t *)((char *)&local_100 + 4)) = (undefined4)((ulong)uVar52 >> 0x20);
            (*(uint32_t *)((char *)&local_100 + 0)) = CONCAT13((char)(int)(*pfVar32 * 255.0),(undefined3)local_100);
            *(undefined4 *)(((unsigned char *)this_01) + 0x428) = (undefined4)local_100;
            pfVar32 = (float *)(pfVar32 + 2);
            uVar52 = local_100;
          }
          if ((uVar11 >> 0xb & 1) != 0) {
            (*(uint16_t *)((char *)&local_100 + 0)) =
                 CONCAT11((char)(*(ushort *)(pfVar32 + 1) >> 8),*(undefined1 *)((long)pfVar32 + 6));
            lift_store_n(&local_100, 0, 3, (uint64_t)(CONCAT12((char)*(ushort *)(pfVar32 + 1),(undefined2)local_100)));
            (*(uint32_t *)((char *)&local_100 + 4)) = (undefined4)((ulong)uVar52 >> 0x20);
            (*(uint32_t *)((char *)&local_100 + 0)) = CONCAT13((char)(int)(*pfVar32 * 255.0),(undefined3)local_100);
            pfVar32 = (float *)(pfVar32 + 2);
            *(undefined4 *)(((unsigned char *)this_01) + 0x458) = (undefined4)local_100;
            goto joined_r0x00408094;
          }
          local_100 = uVar52;
          if ((uVar9 >> 3 & 1) == 0) goto LAB_00407c34;
LAB_00407b3c:
          *(float *)(((unsigned char *)this_01) + 0x414) = fVar60 + *(float *)(((unsigned char *)this_01) + 0x414);
          *(float *)(((unsigned char *)this_01) + 0x444) = fVar60 + *(float *)(((unsigned char *)this_01) + 0x444);
          *(float *)(((unsigned char *)this_01) + 0x42c) = fVar60 + *(float *)(((unsigned char *)this_01) + 0x42c);
          *(float *)(((unsigned char *)this_01) + 0x45c) = fVar60 + *(float *)(((unsigned char *)this_01) + 0x45c);
          if ((uVar9 >> 4 & 1) != 0) goto LAB_00407c38;
LAB_00407b70:
          if ((uVar8 & 2) == 0) goto LAB_00407c70;
LAB_00407b78:
          fVar51 = *(float *)(((unsigned char *)this_01) + 0x414);
          fVar58 = *(float *)(((unsigned char *)this_01) + 0x444);
          fVar64 = -1.0;
          fVar59 = (fVar51 - fVar58) * 0.5;
          fVar50 = fVar58 + fVar59;
          if ((uVar8 & 4) != 0) goto LAB_00407c90;
LAB_00407b98:
          fVar53 = *(float *)(((unsigned char *)this_01) + 0x430);
          fVar54 = *(float *)(((unsigned char *)this_01) + 0x418);
          fVar23 = 1.0;
          fVar62 = 1.0;
          fVar60 = (fVar53 - fVar54) * 0.5;
          fVar61 = fVar54 + fVar60;
        }
        else {
joined_r0x00408094:
          if ((uVar9 >> 3 & 1) != 0) goto LAB_00407b3c;
LAB_00407c34:
          if ((uVar9 >> 4 & 1) == 0) goto LAB_00407b70;
LAB_00407c38:
          *(float *)(((unsigned char *)this_01) + 0x418) = fVar61 + *(float *)(((unsigned char *)this_01) + 0x418);
          *(float *)(((unsigned char *)this_01) + 0x448) = fVar61 + *(float *)(((unsigned char *)this_01) + 0x448);
          *(float *)(((unsigned char *)this_01) + 0x430) = fVar61 + *(float *)(((unsigned char *)this_01) + 0x430);
          *(float *)(((unsigned char *)this_01) + 0x460) = fVar61 + *(float *)(((unsigned char *)this_01) + 0x460);
          if ((uVar8 & 2) != 0) goto LAB_00407b78;
LAB_00407c70:
          fVar58 = *(float *)(((unsigned char *)this_01) + 0x444);
          fVar51 = *(float *)(((unsigned char *)this_01) + 0x414);
          fVar64 = 1.0;
          fVar59 = (fVar58 - fVar51) * 0.5;
          fVar50 = fVar51 + fVar59;
          if ((uVar8 & 4) == 0) goto LAB_00407b98;
LAB_00407c90:
          fVar54 = *(float *)(((unsigned char *)this_01) + 0x418);
          fVar53 = *(float *)(((unsigned char *)this_01) + 0x430);
          fVar23 = -1.0;
          fVar62 = -1.0;
          fVar60 = (fVar54 - fVar53) * 0.5;
          fVar61 = fVar53 + fVar60;
        }
        if ((uVar9 >> 6 & 1) != 0) {
          fVar64 = fVar63 * fVar59 * fVar64;
          fVar51 = fVar50 - fVar64;
          fVar58 = fVar50 + fVar64;
          *(float *)(((unsigned char *)this_01) + 0x414) = fVar51;
          *(float *)(((unsigned char *)this_01) + 0x444) = fVar58;
          *(float *)(((unsigned char *)this_01) + 0x42c) = fVar51;
          *(float *)(((unsigned char *)this_01) + 0x45c) = fVar58;
          fVar62 = fVar23;
        }
        if ((uVar9 >> 7 & 1) != 0) {
          fVar62 = local_2fc * fVar60 * fVar62;
          fVar54 = fVar61 - fVar62;
          fVar53 = fVar61 + fVar62;
          *(float *)(((unsigned char *)this_01) + 0x418) = fVar54;
          *(float *)(((unsigned char *)this_01) + 0x448) = fVar54;
          *(float *)(((unsigned char *)this_01) + 0x430) = fVar53;
          *(float *)(((unsigned char *)this_01) + 0x460) = fVar53;
        }
        if ((uVar9 >> 5 & 1) != 0) {
          sincosf(local_2f8 * 0.017453292,&local_284,&local_288);
          fVar59 = *(float *)(((unsigned char *)this_01) + 0x42c);
          fVar64 = *(float *)(((unsigned char *)this_01) + 0x45c);
          *(float *)(((unsigned char *)this_01) + 0x414) =
               fVar50 + (local_288 * (fVar51 - fVar50) - local_284 * (fVar54 - fVar61));
          *(float *)(((unsigned char *)this_01) + 0x418) =
               fVar61 + local_284 * (fVar51 - fVar50) + local_288 * (fVar54 - fVar61);
          *(float *)(((unsigned char *)this_01) + 0x444) =
               fVar50 + (local_288 * (fVar58 - fVar50) -
                        local_284 * (*(float *)(((unsigned char *)this_01) + 0x448) - fVar61));
          *(float *)(((unsigned char *)this_01) + 0x448) =
               fVar61 + local_284 * (fVar58 - fVar50) +
                        local_288 * (*(float *)(((unsigned char *)this_01) + 0x448) - fVar61);
          *(float *)(((unsigned char *)this_01) + 0x42c) =
               fVar50 + (local_288 * (fVar59 - fVar50) - local_284 * (fVar53 - fVar61));
          *(float *)(((unsigned char *)this_01) + 0x430) =
               fVar61 + local_284 * (fVar59 - fVar50) + local_288 * (fVar53 - fVar61);
          *(float *)(((unsigned char *)this_01) + 0x45c) =
               fVar50 + (local_288 * (fVar64 - fVar50) -
                        local_284 * (*(float *)(((unsigned char *)this_01) + 0x460) - fVar61));
          *(float *)(((unsigned char *)this_01) + 0x460) =
               fVar61 + local_284 * (fVar64 - fVar50) +
                        local_288 * (*(float *)(((unsigned char *)this_01) + 0x460) - fVar61);
        }
        if (*(short *)(lVar2 + lVar40 * 0x1c + 8) == 3) {
          lVar40 = *(long *)(((unsigned char *)this_01) + 0x5e0);
          iVar39 = param_1;
          if (*(char *)(lVar40 + 0x1780) == '\0') {
            uVar38 = (uint)fVar28 & 1;
            uVar31 = (uint)fVar28 >> 1 & 1;
            uVar36 = (uint)fVar28 >> 2 & 1;
            if (((uint)fVar28 >> 3 & 1) != 0) goto LAB_00407e70;
          }
          else {
            local_2ec = *(float *)(lVar40 + 0x1788);
            fVar41 = *(float *)(lVar40 + 0x1784);
            local_300 = *(float *)(lVar40 + 0x1790);
            local_2f0 = *(float *)(lVar40 + 0x178c);
            uVar38 = (uint)(*(char *)(lVar40 + 0x1794) != '\0');
            uVar31 = (uint)(*(char *)(lVar40 + 0x1795) != '\0');
            uVar36 = (uint)(*(char *)(lVar40 + 0x1796) != '\0');
            if (*(char *)(lVar40 + 0x1797) != '\0') {
LAB_00407e70:
              fVar50 = *(float *)(((unsigned char *)this_01) + 0x5e8) + param_2 / (1.0 / (float)*(int *)(((unsigned char *)self) + 6000));
              *(float *)(((unsigned char *)this_01) + 0x5e8) = fVar50;
              iVar39 = (int)fVar50;
            }
          }
          if ((((int)local_2f4 <= iVar39) &&
              (iVar39 = (int)(local_2f0 * (float)(iVar39 - (int)local_2f4)), -1 < iVar39)) &&
             (iVar12 = (int)local_2ec - (int)fVar41, -1 < iVar12)) {
            iVar35 = iVar12 + 1;
            *(uint *)(lVar40 + 0x1760) = uVar6;
            lVar40 = *(long *)(((unsigned char *)this_01) + 0x5e0);
            iVar37 = 0;
            if (iVar35 != 0) {
              iVar37 = iVar39 / iVar35;
            }
            *(float *)(lVar40 + 0x1764) = local_2c4;
            *(float *)(lVar40 + 0x1768) = local_2c8;
            if (uVar38 == 0 && (int)local_300 << uVar36 <= iVar37) {
              iVar37 = ((int)local_300 << uVar36) + -1;
              iVar39 = iVar12;
            }
            *(float *)(lVar40 + 0x176c) = local_2cc;
            iVar12 = 0;
            if (iVar35 != 0) {
              iVar12 = iVar39 / iVar35;
            }
            iVar39 = iVar39 - iVar12 * iVar35;
            *(unsigned char *)(*(long *)(((unsigned char *)this_01) + 0x5e0) + 0x558) = ((unsigned char *)self)[0x558];
            lVar40 = *(long *)(((unsigned char *)this_01) + 0x5e0);
            uVar27 = *(undefined4 *)(((unsigned char *)self) + 0x177c);
            *(undefined8 *)(lVar40 + 0x1774) = *(undefined8 *)(((unsigned char *)self) + 0x1774);
            *(undefined4 *)(lVar40 + 0x177c) = uVar27;
            iVar12 = (int)local_2ec - iVar39;
            if (uVar31 == (uVar36 & iVar37 % 2 == 1)) {
              iVar12 = iVar39 + (int)fVar41;
            }
            *(float *)(*(long *)(((unsigned char *)this_01) + 0x5e0) + 0x544) = (float)iVar12;
          }
        }
        cocos2d_Vec3_dtor((Vec3 *)aVStack_140);
        uVar20 = (ulong)*(short *)(lVar5 + 0xc);
        lVar42 = lVar42 + 1;
      } while (lVar42 < (long)uVar20);
      if (1 < *(short *)(lVar5 + 0xc)) {
        psVar43 = (short *)(lVar46 + lVar44 + 0x22);
        lVar42 = 1;
        do {
          if (*(char *)(*(long *)(*(long *)(((unsigned char *)self) + 0x520) + (long)*psVar43 * 8) + 0x5d4) != '\0') {
            *(undefined1 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x520) + lVar42 * 8) + 0x5d4) = 1;
            uVar20 = (ulong)*(ushort *)(lVar5 + 0xc);
          }
          lVar42 = lVar42 + 1;
          psVar43 = (short *)(psVar43 + 0xe);
        } while (lVar42 < (short)uVar20);
      }
    }
                    /* try { // try from 004080f0 to 004080f7 has its CatchHandler @ 004086e4 */
    cocos2d_Mat4_Mat4((Mat4 *)&local_100);
                    /* try { // try from 004080f8 to 004080ff has its CatchHandler @ 004086dc */
    cocos2d_Mat4_Mat4((Mat4 *)aVStack_140);
    puVar17 = (decltype(puVar17))lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
    sVar26 = *(short *)(lVar5 + 0xc);
    if (0 < sVar26) {
      lVar42 = 0;
      psVar43 = (short *)(lVar46 + lVar44 + 6);
      do {
        pNVar45 = (Node *)(*(Node **)(*(long *)(((unsigned char *)self) + 0x520) + lVar42 * 8));
        if (((unsigned char *)pNVar45)[0x5d4] != (unsigned char)0x0) {
          if (lVar42 == 0) {
            uStack_f8 = *(undefined8 *)(puVar17 + 8);
            local_100 = *(undefined8 *)puVar17;
            uStack_e8 = *(undefined8 *)(puVar17 + 0x18);
            uStack_f0 = *(undefined8 *)(puVar17 + 0x10);
            uStack_d8 = *(undefined8 *)(puVar17 + 0x28);
            local_e0 = *(undefined8 *)(puVar17 + 0x20);
            uStack_c8 = *(undefined8 *)(puVar17 + 0x38);
            uStack_d0 = *(undefined8 *)(puVar17 + 0x30);
                    /* try { // try from 00408194 to 0040819b has its CatchHandler @ 00408798 */
            cocos2d_Mat4_createRotationX(*(float *)(((unsigned char *)pNVar45) + 0x5a0) * -0.017453292,(Mat4 *)aVStack_140);
                    /* try { // try from 0040819c to 004081a7 has its CatchHandler @ 00408704 */
            cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 004081a8 to 004081b3 has its CatchHandler @ 00408700 */
            cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
            uStack_f8 = uStack_178;
            local_100 = local_180;
            uStack_e8 = uStack_168;
            uStack_f0 = uStack_170;
            uStack_d8 = uStack_158;
            local_e0 = local_160;
            uStack_c8 = uStack_148;
            uStack_d0 = uStack_150;
            cocos2d_Mat4_dtor((Mat4 *)&local_180);
                    /* try { // try from 004081d8 to 004081df has its CatchHandler @ 00408798 */
            cocos2d_Mat4_createRotationY(*(float *)(((unsigned char *)pNVar45) + 0x5a4) * -0.017453292,(Mat4 *)aVStack_140);
                    /* try { // try from 004081e0 to 004081eb has its CatchHandler @ 00408718 */
            cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 004081ec to 004081f7 has its CatchHandler @ 00408714 */
            cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
            uStack_f8 = uStack_178;
            local_100 = local_180;
            uStack_e8 = uStack_168;
            uStack_f0 = uStack_170;
            uStack_d8 = uStack_158;
            local_e0 = local_160;
            uStack_c8 = uStack_148;
            uStack_d0 = uStack_150;
            cocos2d_Mat4_dtor((Mat4 *)&local_180);
                    /* try { // try from 00408210 to 0040821b has its CatchHandler @ 00408710 */
            uVar20 = (decltype(uVar20))cocos2d_Sprite_isFlippedX((Sprite *)self);
                    /* try { // try from 00408220 to 0040824b has its CatchHandler @ 00408724 */
            uVar49 = (decltype(uVar49))cocos2d_Sprite_isFlippedY((Sprite *)self);
            fVar50 = -1.0;
            if ((uVar20 & 1) == 0) {
              fVar50 = 1.0;
            }
            fVar51 = -1.0;
            if ((uVar49 & 1) == 0) {
              fVar51 = 1.0;
            }
            cocos2d_Mat4_createScale(fVar50,fVar51,1.0,(Mat4 *)aVStack_140);
                    /* try { // try from 0040824c to 00408257 has its CatchHandler @ 0040870c */
            cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 00408258 to 00408263 has its CatchHandler @ 00408708 */
            cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
            uStack_f8 = uStack_178;
            local_100 = local_180;
            uStack_e8 = uStack_168;
            uStack_f0 = uStack_170;
            uStack_d8 = uStack_158;
            local_e0 = local_160;
            uStack_c8 = uStack_148;
            uStack_d0 = uStack_150;
            cocos2d_Mat4_dtor((Mat4 *)&local_180);
          }
          else {
            lVar44 = *(long *)(*(long *)(((unsigned char *)self) + 0x520) + (long)*psVar43 * 8);
            uStack_d8 = *(undefined8 *)(lVar44 + 0x528);
            local_e0 = *(undefined8 *)(lVar44 + 0x520);
            uStack_c8 = *(undefined8 *)(lVar44 + 0x538);
            uStack_d0 = *(undefined8 *)(lVar44 + 0x530);
            uStack_f8 = *(undefined8 *)(lVar44 + 0x508);
            local_100 = *(undefined8 *)(lVar44 + 0x500);
            uStack_e8 = *(undefined8 *)(lVar44 + 0x518);
            uStack_f0 = *(undefined8 *)(lVar44 + 0x510);
          }
                    /* try { // try from 00408284 to 0040828f has its CatchHandler @ 00408798 */
          cocos2d_Mat4_createTranslation(*(float *)(((unsigned char *)pNVar45) + 0x548),*(float *)(((unsigned char *)pNVar45) + 0x54c),0.0,(Mat4 *)aVStack_140
                    );
                    /* try { // try from 00408290 to 0040829b has its CatchHandler @ 00408738 */
          cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 0040829c to 004082a7 has its CatchHandler @ 00408740 */
          cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
          uStack_f8 = uStack_178;
          local_100 = local_180;
          uStack_e8 = uStack_168;
          uStack_f0 = uStack_170;
          uStack_d8 = uStack_158;
          local_e0 = local_160;
          uStack_c8 = uStack_148;
          uStack_d0 = uStack_150;
          cocos2d_Mat4_dtor((Mat4 *)&local_180);
                    /* try { // try from 004082cc to 004082d3 has its CatchHandler @ 00408798 */
          cocos2d_Mat4_createRotationX(*(float *)(((unsigned char *)pNVar45) + 0x55c) * -0.017453292,(Mat4 *)aVStack_140);
                    /* try { // try from 004082d4 to 004082df has its CatchHandler @ 00408748 */
          cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 004082e0 to 004082eb has its CatchHandler @ 00408750 */
          cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
          uStack_f8 = uStack_178;
          local_100 = local_180;
          uStack_e8 = uStack_168;
          uStack_f0 = uStack_170;
          uStack_d8 = uStack_158;
          local_e0 = local_160;
          uStack_c8 = uStack_148;
          uStack_d0 = uStack_150;
          cocos2d_Mat4_dtor((Mat4 *)&local_180);
                    /* try { // try from 00408310 to 00408317 has its CatchHandler @ 00408798 */
          cocos2d_Mat4_createRotationY(*(float *)(((unsigned char *)pNVar45) + 0x560) * -0.017453292,(Mat4 *)aVStack_140);
                    /* try { // try from 00408318 to 00408323 has its CatchHandler @ 00408764 */
          cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 00408324 to 0040832f has its CatchHandler @ 0040873c */
          cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
          uStack_f8 = uStack_178;
          local_100 = local_180;
          uStack_e8 = uStack_168;
          uStack_f0 = uStack_170;
          uStack_d8 = uStack_158;
          local_e0 = local_160;
          uStack_c8 = uStack_148;
          uStack_d0 = uStack_150;
          cocos2d_Mat4_dtor((Mat4 *)&local_180);
                    /* try { // try from 00408354 to 0040835b has its CatchHandler @ 00408798 */
          cocos2d_Mat4_createRotationZ(*(float *)(((unsigned char *)pNVar45) + 0x564) * -0.017453292,(Mat4 *)aVStack_140);
                    /* try { // try from 0040835c to 00408367 has its CatchHandler @ 00408744 */
          cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 00408368 to 00408373 has its CatchHandler @ 0040874c */
          cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
          uStack_f8 = uStack_178;
          local_100 = local_180;
          uStack_e8 = uStack_168;
          uStack_f0 = uStack_170;
          uStack_d8 = uStack_158;
          local_e0 = local_160;
          uStack_c8 = uStack_148;
          uStack_d0 = uStack_150;
          cocos2d_Mat4_dtor((Mat4 *)&local_180);
                    /* try { // try from 00408394 to 0040839f has its CatchHandler @ 00408798 */
          cocos2d_Mat4_createScale(*(float *)(((unsigned char *)pNVar45) + 0x568),*(float *)(((unsigned char *)pNVar45) + 0x56c),1.0,(Mat4 *)aVStack_140
                    );
                    /* try { // try from 004083a0 to 004083ab has its CatchHandler @ 00408760 */
          cocos2d_Mat4_Mat4((Mat4 *)&local_180,(Mat4 *)&local_100);
                    /* try { // try from 004083ac to 004083b7 has its CatchHandler @ 00408734 */
          cocos2d_Mat4_multiply((Mat4 *)&local_180,(Mat4 *)aVStack_140);
          uStack_f8 = uStack_178;
          local_100 = local_180;
          uStack_e8 = uStack_168;
          uStack_f0 = uStack_170;
          uStack_d8 = uStack_158;
          local_e0 = local_160;
          uStack_c8 = uStack_148;
          uStack_d0 = uStack_150;
          cocos2d_Mat4_dtor((Mat4 *)&local_180);
          ((unsigned char *)pNVar45)[0x5d4] = (unsigned char)0x0;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x538) = uStack_c8;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x530) = uStack_d0;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x528) = uStack_d8;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x520) = local_e0;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x518) = uStack_e8;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x510) = uStack_f0;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x508) = uStack_f8;
          *(undefined8 *)(((unsigned char *)pNVar45) + 0x500) = local_100;
                    /* try { // try from 004083ec to 004083f7 has its CatchHandler @ 00408798 */
          cocos2d_Node_setAdditionalTransform(pNVar45,(Mat4 *)0x0);
          ((unsigned char *)pNVar45)[0xf4] = (unsigned char)0x1;
          sVar26 = *(short *)(lVar5 + 0xc);
        }
        lVar42 = lVar42 + 1;
        psVar43 = (short *)(psVar43 + 0xe);
      } while (lVar42 < sVar26);
    }
    if (((unsigned char *)self)[0x557] == (unsigned char)0x0) {
      if (0 < sVar26) {
        lVar42 = 0;
        do {
          lVar44 = *(long *)(*(long *)(((unsigned char *)self) + 0x520) + lVar42 * 8);
          if (*(long *)(lVar44 + 0x5f0) != 0) {
            iVar39 = *(int *)(lVar44 + 0x5c8);
            iVar12 = *(int *)(lVar44 + 0x5c4);
            fVar50 = *(float *)(lVar44 + 0x5cc);
            uVar6 = *(uint *)(lVar44 + 0x5d0);
            if (*(char *)(lVar44 + 0x784) == '\0') {
              *(undefined1 *)(lVar44 + 0x784) = 1;
              *(float *)(lVar44 + 0x788) = (float)iVar39;
            }
            *(float *)(lVar44 + 0x6e8) = (float)*(int *)(lVar44 + 0x570) / 255.0;
            *(unsigned char *)(*(long *)(lVar44 + 0x5f0) + 0x89) = ((unsigned char *)self)[0x558];
            *(long *)(*(long *)(lVar44 + 0x5f0) + 0x90) = lVar44;
            if (*(char *)(lVar44 + 0x59e) != '\0') {
              if ((uVar6 & 1) == 0) {
                iVar12 = param_1 - iVar12;
                if (-1 < iVar12) {
                  *(float *)(lVar44 + 0x788) = fVar50 * (float)iVar12 + (float)iVar39;
                  uVar27 = *(undefined4 *)(((unsigned char *)self) + 0x17c8);
                  if (*(char *)(*(long *)(*(long *)(lVar44 + 0x5f0) + 8) + 0x2c) != '\0') {
                    uVar27 = 0;
                  }
                  *(undefined4 *)(*(long *)(lVar44 + 0x5f0) + 0x84) = uVar27;
                    /* try { // try from 004084f4 to 00408517 has its CatchHandler @ 004086ec */
                  lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x58), *(long **)(lVar44 + 0x5f0));
                  lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x10), *(long **)(lVar44 + 0x5f0));
                  lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x68), *(long **)(lVar44 + 0x5f0));
                }
              }
              else if (*(char *)(lVar44 + 0x784) != '\0') {
                *(float *)(lVar44 + 0x788) =
                     *(float *)(lVar44 + 0x788) +
                     fVar50 * (param_2 / (1.0 / (float)*(int *)(((unsigned char *)self) + 6000)));
                    /* try { // try from 00408554 to 0040858f has its CatchHandler @ 004086f4 */
                lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x28), *(long **)(lVar44 + 0x5f0),1);
                lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x58), *(undefined4 *)(lVar44 + 0x788));
                lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x10), *(long **)(lVar44 + 0x5f0));
                lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x68), *(long **)(lVar44 + 0x5f0));
              }
                    /* try { // try from 00408438 to 0040843b has its CatchHandler @ 004086f0 */
              lift_icall((void *)(**(long **)(lVar44 + 0x5f0) + 0x70), *(long **)(lVar44 + 0x5f0));
            }
          }
          lVar42 = lVar42 + 1;
        } while (lVar42 < *(short *)(lVar5 + 0xc));
      }
      if (*(long *)(((unsigned char *)self) + 0x1798) != 0) {
        *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x538) + 0x2d) = 1;
                    /* try { // try from 004085b4 to 004085db has its CatchHandler @ 004086d8 */
        lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x1798) + 0x160), *(long **)(((unsigned char *)self) + 0x1798),1);
        lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x1798) + 0x520), *(long **)(((unsigned char *)self) + 0x1798), 0,0,0,0);
        if (0 < *(short *)(lVar5 + 0xc)) {
          lVar42 = 0;
          do {
            pNVar45 = *(Node **)(*(long *)(((unsigned char *)self) + 0x520) +
                                (long)*(int *)(((unsigned char *)self) + lVar42 * 4 + 0xf60) * 8);
                    /* try { // try from 004085fc to 00408617 has its CatchHandler @ 00408728 */
            cocos2d_Node_visit(pNVar45);
            lift_icall((void *)(*(long *)((unsigned char *)pNVar45) + 0x160), pNVar45,0);
            lVar42 = lVar42 + 1;
          } while (lVar42 < *(short *)(lVar5 + 0xc));
        }
                    /* try { // try from 00408634 to 00408637 has its CatchHandler @ 004086d8 */
        lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x1798) + 0x538), *(long **)(((unsigned char *)self) + 0x1798));
        *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x538) + 0x2d) = 0;
      }
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x557) = 0x0;
    *(int *)(((unsigned char *)self) + 0x55c) = param_1;
    cocos2d_Mat4_dtor((Mat4 *)aVStack_140);
    cocos2d_Mat4_dtor((Mat4 *)&local_100);
    cocos2d_Vec3_dtor((Vec3 *)aVStack_238);
    cocos2d_Vec3_dtor((Vec3 *)aVStack_250);
    cocos2d_Vec3_dtor((Vec3 *)aVStack_268);
    cocos2d_Vec3_dtor((Vec3 *)aVStack_280);
  }
  if (*(long *)(lVar16 + 0x28) != local_b8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_setFrame(0x306a08UL, (void *)static_cast<void (*)(Player *, int, float)>(&ss_Player_setFrame));
