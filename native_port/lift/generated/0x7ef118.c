#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawSegment @ 0x7ef118

/* cocos2d_DrawNode_drawSegment(cocos2d::Vec2 const&, cocos2d::Vec2 const&, float,
   cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawSegment(DrawNode *self,Vec2 *param_1,Vec2 *param_2,float param_3,Color4F *param_4)

{
  int iVar1;
  long lVar2;
  float fVar3;
  float fVar4;
  void *pvVar5;
  int iVar6;
  long lVar7;
  undefined8 *puVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  undefined4 uStack_210;
  float fStack_20c;
  float local_208;
  float fStack_204;
  float fStack_200;
  undefined4 uStack_1fc;
  float local_1f8;
  float fStack_1f4;
  float fStack_1f0;
  float fStack_1ec;
  undefined4 uStack_1e8;
  float local_1e4;
  float fStack_1e0;
  float local_1d8;
  float fStack_1d4;
  undefined4 uStack_1d0;
  float fStack_1cc;
  float local_1c8;
  float fStack_1c4;
  float fStack_1c0;
  undefined4 uStack_1bc;
  float local_1b8;
  float fStack_1b4;
  float fStack_1b0;
  float fStack_1ac;
  undefined4 uStack_1a8;
  float local_1a4;
  float fStack_1a0;
  float local_198;
  float fStack_194;
  undefined4 uStack_190;
  float fStack_18c;
  float local_188;
  float fStack_184;
  float fStack_180;
  undefined4 uStack_17c;
  float local_178;
  float fStack_174;
  float fStack_170;
  float fStack_16c;
  undefined4 uStack_168;
  float fStack_164;
  float fStack_160;
  float local_158;
  float fStack_154;
  undefined4 uStack_150;
  float fStack_14c;
  float local_148;
  float fStack_144;
  float fStack_140;
  undefined4 uStack_13c;
  float local_138;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  undefined4 uStack_128;
  float local_124;
  float local_120;
  float local_118;
  float fStack_114;
  undefined4 uStack_110;
  float fStack_10c;
  float local_108;
  float fStack_104;
  float fStack_100;
  undefined4 uStack_fc;
  float local_f8;
  float fStack_f4;
  float fStack_f0;
  float fStack_ec;
  undefined4 uStack_e8;
  float local_e4;
  float local_e0;
  float local_d8;
  float fStack_d4;
  undefined4 uStack_d0;
  float fStack_cc;
  float local_c8;
  float fStack_c4;
  float fStack_c0;
  undefined4 uStack_bc;
  float local_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  undefined4 uStack_a8;
  float local_a4;
  float fStack_a0;
  long local_98;
  
  lVar2 = tpidr_el0;
  local_98 = *(long *)(lVar2 + 0x28);
  iVar1 = *(int *)(((unsigned char *)self) + 0x2d8);
  if (iVar1 < *(int *)(((unsigned char *)self) + 0x2dc) + 0x12) {
    iVar6 = iVar1;
    if (iVar1 < 0x13) {
      iVar6 = 0x12;
    }
    *(int *)(((unsigned char *)self) + 0x2d8) = iVar6 + iVar1;
    pvVar5 = realloc(*(void **)(((unsigned char *)self) + 0x2e0),(long)(iVar6 + iVar1) * 0x14);
    *(void **)(((unsigned char *)self) + 0x2e0) = pvVar5;
  }
  fVar23 = *(float *)param_1;
  fVar12 = *(float *)(((unsigned char *)param_1) + 4);
  fVar19 = *(float *)param_2;
  fVar21 = *(float *)(((unsigned char *)param_2) + 4);
  fStack_d4 = fVar19 - fVar23;
  local_d8 = -(fVar21 - fVar12);
                    /* try { // try from 007ef1bc to 007ef1c7 has its CatchHandler @ 007ef640 */
  cocos2d_Vec2_normalize((Vec2 *)&local_d8);
  fVar4 = fStack_d4;
  fVar3 = local_d8;
  lVar7 = *(long *)(((unsigned char *)self) + 0x2e0);
  iVar1 = *(int *)(((unsigned char *)self) + 0x2dc);
  fVar9 = -fStack_d4;
  fVar22 = local_d8 * param_3;
  fVar24 = fStack_d4 * param_3;
  fVar13 = fVar22 + fVar9 * param_3;
  fStack_d4 = fVar21 - (fVar22 + fVar24);
  local_d8 = fVar19 - fVar13;
                    /* try { // try from 007ef204 to 007ef20b has its CatchHandler @ 007ef63c */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_d0,param_4);
  fVar14 = fVar22 - fVar9 * param_3;
  fVar10 = fVar3 - fVar4;
  fVar18 = fVar3 + fVar4;
  fVar16 = fVar19 + fVar14;
  fVar17 = fVar21 + (fVar24 - fVar22);
  fStack_cc = -fVar10;
  local_c8 = -fVar18;
  fStack_c4 = fVar16;
  fStack_c0 = fVar17;
                    /* try { // try from 007ef250 to 007ef257 has its CatchHandler @ 007ef638 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_bc,param_4);
  fVar11 = fVar19 - fVar22;
  fVar15 = fVar21 - fVar24;
  local_b8 = fVar18;
  fStack_b4 = fVar4 - fVar3;
  fStack_b0 = fVar11;
  fStack_ac = fVar15;
                    /* try { // try from 007ef27c to 007ef283 has its CatchHandler @ 007ef634 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_a8,param_4);
  fVar19 = fVar19 + fVar22;
  fVar20 = -fVar3;
  puVar8 = (undefined8 *)(lVar7 + (long)iVar1 * 0x14);
  fVar21 = fVar21 + fVar24;
  puVar8[1] = (undefined8)(CONCAT44(fStack_cc,uStack_d0));
  *puVar8 = (undefined8)(CONCAT44(fStack_d4,local_d8));
  puVar8[3] = (undefined8)(CONCAT44(uStack_bc,fStack_c0));
  puVar8[2] = (undefined8)(CONCAT44(fStack_c4,local_c8));
  *(ulong *)((long)puVar8 + 0x34) = CONCAT44(fVar9,fVar20);
  *(ulong *)((long)puVar8 + 0x2c) = CONCAT44(uStack_a8,fStack_ac);
  puVar8[5] = (undefined8)(CONCAT44(fStack_ac,fStack_b0));
  puVar8[4] = (undefined8)(CONCAT44(fStack_b4,local_b8));
  local_118 = fVar19;
  fStack_114 = fVar21;
  local_a4 = fVar20;
  fStack_a0 = fVar9;
                    /* try { // try from 007ef2d8 to 007ef2df has its CatchHandler @ 007ef630 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_110,param_4);
  fStack_10c = fVar3;
  local_108 = fVar4;
  fStack_104 = fVar16;
  fStack_100 = fVar17;
                    /* try { // try from 007ef2fc to 007ef303 has its CatchHandler @ 007ef62c */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_fc,param_4);
  local_f8 = fVar18;
  fStack_f4 = fVar4 - fVar3;
  fStack_f0 = fVar11;
  fStack_ec = fVar15;
                    /* try { // try from 007ef328 to 007ef32f has its CatchHandler @ 007ef628 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_e8,param_4);
  puVar8[0xe] = (undefined8)(CONCAT44(fVar9,fVar20));
  puVar8[0xd] = (undefined8)(CONCAT44(uStack_e8,fStack_ec));
  *(ulong *)((long)puVar8 + 100) = CONCAT44(fStack_ec,fStack_f0);
  *(ulong *)((long)puVar8 + 0x5c) = CONCAT44(fStack_f4,local_f8);
  *(ulong *)((long)puVar8 + 0x54) = CONCAT44(uStack_fc,fStack_100);
  *(ulong *)((long)puVar8 + 0x4c) = CONCAT44(fStack_104,local_108);
  *(ulong *)((long)puVar8 + 0x44) = CONCAT44(fStack_10c,uStack_110);
  *(ulong *)((long)puVar8 + 0x3c) = CONCAT44(fStack_114,local_118);
  local_158 = fVar19;
  fStack_154 = fVar21;
  local_e4 = fVar20;
  local_e0 = fVar9;
                    /* try { // try from 007ef380 to 007ef387 has its CatchHandler @ 007ef624 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_150,param_4);
  fVar16 = fVar23 - fVar22;
  local_148 = fVar4;
  fVar17 = fVar12 - fVar24;
  fStack_14c = fVar3;
  fStack_144 = fVar16;
  fStack_140 = fVar17;
                    /* try { // try from 007ef3b4 to 007ef3bb has its CatchHandler @ 007ef620 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_13c,param_4);
  local_138 = fVar20;
  fStack_134 = fVar9;
  fStack_130 = fVar11;
  fStack_12c = fVar15;
                    /* try { // try from 007ef3dc to 007ef3e3 has its CatchHandler @ 007ef61c */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_128,param_4);
  *(ulong *)((long)puVar8 + 0xac) = CONCAT44(fVar9,fVar20);
  *(ulong *)((long)puVar8 + 0xa4) = CONCAT44(uStack_128,fStack_12c);
  puVar8[0x14] = (undefined8)(CONCAT44(fStack_12c,fStack_130));
  puVar8[0x13] = (undefined8)(CONCAT44(fStack_134,local_138));
  puVar8[0x12] = (undefined8)(CONCAT44(uStack_13c,fStack_140));
  puVar8[0x11] = (undefined8)(CONCAT44(fStack_144,local_148));
  puVar8[0x10] = (undefined8)(CONCAT44(fStack_14c,uStack_150));
  puVar8[0xf] = (undefined8)(CONCAT44(fStack_154,local_158));
  local_198 = fVar19;
  fStack_194 = fVar21;
  local_124 = fVar20;
  local_120 = fVar9;
                    /* try { // try from 007ef430 to 007ef437 has its CatchHandler @ 007ef618 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_190,param_4);
  fStack_18c = fVar3;
  local_188 = fVar4;
  fStack_184 = fVar16;
  fStack_180 = fVar17;
                    /* try { // try from 007ef448 to 007ef44f has its CatchHandler @ 007ef614 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_17c,param_4);
  fVar11 = fVar23 + fVar22;
  fVar19 = fVar12 + fVar24;
  local_178 = fVar20;
  fStack_174 = fVar9;
  fStack_170 = fVar11;
  fStack_16c = fVar19;
                    /* try { // try from 007ef470 to 007ef477 has its CatchHandler @ 007ef610 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_168,param_4);
  fStack_164 = fVar3;
  fStack_160 = fVar4;
  fVar14 = fVar23 - fVar14;
  fVar15 = fVar12 - (fVar24 - fVar22);
  *(ulong *)((long)puVar8 + 0xcc) = CONCAT44(uStack_17c,fStack_180);
  *(ulong *)((long)puVar8 + 0xc4) = CONCAT44(fStack_184,local_188);
  *(ulong *)((long)puVar8 + 0xbc) = CONCAT44(fStack_18c,uStack_190);
  *(ulong *)((long)puVar8 + 0xb4) = CONCAT44(fStack_194,local_198);
  puVar8[0x1d] = (undefined8)(CONCAT44(fVar4,fVar3));
  puVar8[0x1c] = (undefined8)(CONCAT44(uStack_168,fStack_16c));
  *(ulong *)((long)puVar8 + 0xdc) = CONCAT44(fStack_16c,fStack_170);
  *(ulong *)((long)puVar8 + 0xd4) = CONCAT44(fStack_174,local_178);
  local_1d8 = fVar14;
  fStack_1d4 = fVar15;
                    /* try { // try from 007ef4b8 to 007ef4bf has its CatchHandler @ 007ef60c */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_1d0,param_4);
  fStack_1cc = fVar9 - fVar3;
  local_1c8 = fVar10;
  fStack_1c4 = fVar16;
  fStack_1c0 = fVar17;
                    /* try { // try from 007ef4dc to 007ef4e3 has its CatchHandler @ 007ef608 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_1bc,param_4);
  local_1b8 = fVar20;
  fStack_1b4 = fVar9;
  fStack_1b0 = fVar11;
  fStack_1ac = fVar19;
                    /* try { // try from 007ef4f8 to 007ef4ff has its CatchHandler @ 007ef604 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_1a8,param_4);
  local_1a4 = fVar3;
  fStack_1a0 = fVar4;
  puVar8[0x1f] = (undefined8)(CONCAT44(fStack_1cc,uStack_1d0));
  puVar8[0x1e] = (undefined8)(CONCAT44(fStack_1d4,local_1d8));
  puVar8[0x21] = (undefined8)(CONCAT44(uStack_1bc,fStack_1c0));
  puVar8[0x20] = (undefined8)(CONCAT44(fStack_1c4,local_1c8));
  *(ulong *)((long)puVar8 + 0x124) = CONCAT44(fVar4,fVar3);
  *(ulong *)((long)puVar8 + 0x11c) = CONCAT44(uStack_1a8,fStack_1ac);
  puVar8[0x23] = (undefined8)(CONCAT44(fStack_1ac,fStack_1b0));
  puVar8[0x22] = (undefined8)(CONCAT44(fStack_1b4,local_1b8));
                    /* try { // try from 007ef534 to 007ef53b has its CatchHandler @ 007ef600 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_210,param_4);
  fStack_204 = fVar23 + fVar13;
  fStack_200 = fVar12 + fVar22 + fVar24;
  fStack_20c = fVar9 - fVar3;
  local_208 = fVar10;
                    /* try { // try from 007ef55c to 007ef563 has its CatchHandler @ 007ef5fc */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_1fc,param_4);
  local_1f8 = fVar10;
  fStack_1f4 = fVar18;
  fStack_1f0 = fVar11;
  fStack_1ec = fVar19;
                    /* try { // try from 007ef578 to 007ef57f has its CatchHandler @ 007ef5f8 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_1e8,param_4);
  local_1e4 = fVar3;
  fStack_1e0 = fVar4;
  *(ulong *)((long)puVar8 + 0x134) = CONCAT44(fStack_20c,uStack_210);
  *(ulong *)((long)puVar8 + 300) = CONCAT44(fVar15,fVar14);
  *(ulong *)((long)puVar8 + 0x144) = CONCAT44(uStack_1fc,fStack_200);
  *(ulong *)((long)puVar8 + 0x13c) = CONCAT44(fStack_204,local_208);
  puVar8[0x2c] = (undefined8)(CONCAT44(fVar4,fVar3));
  puVar8[0x2b] = (undefined8)(CONCAT44(uStack_1e8,fStack_1ec));
  *(ulong *)((long)puVar8 + 0x154) = CONCAT44(fStack_1ec,fStack_1f0);
  *(ulong *)((long)puVar8 + 0x14c) = CONCAT44(fStack_1f4,local_1f8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x420) = 0x1;
  *(int *)(((unsigned char *)self) + 0x2dc) = *(int *)(((unsigned char *)self) + 0x2dc) + 0x12;
  if (*(long *)(lVar2 + 0x28) != local_98) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawSegment(0x6ef118UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, float, Color4F *)>(&cocos2d_DrawNode_drawSegment));
