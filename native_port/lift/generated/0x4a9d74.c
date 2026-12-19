#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_fminnm(...);
// drawFadeSlant @ 0x4a9d74

/* LiteDraw_drawFadeSlant(unsigned int, float, bool) */

void __thiscall LiteDraw_drawFadeSlant(LiteDraw *self,uint param_1,float param_2,bool param_3)

{
  long lVar1;
  uchar uVar2;
  uchar uVar3;
  long *plVar4;
  Size *pSVar5;
  uchar uVar6;
  uchar uVar7;
  undefined8 *puVar8;
  DrawNode *this_00;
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
  float local_108;
  float fStack_104;
  float local_100;
  float fStack_fc;
  undefined4 uStack_f8;
  undefined4 uStack_f4;
  undefined4 uStack_f0;
  float local_ec;
  float fStack_e8;
  undefined4 uStack_e4;
  undefined8 local_e0;
  float fStack_d8;
  float fStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  float local_c4;
  float fStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  float fStack_b0;
  float fStack_ac;
  undefined4 uStack_a8;
  undefined4 local_a4;
  undefined4 uStack_a0;
  float fStack_9c;
  float fStack_98;
  undefined4 uStack_94;
  undefined8 uStack_90;
  long local_88;
  
  lVar1 = tpidr_el0;
  local_88 = *(long *)(lVar1 + 0x28);
  plVar4 = (long *)lift_icall((void *)(**(long **)((unsigned char *)self) + 0x250), *(long **)((unsigned char *)self));
  pSVar5 = (Size *)lift_icall((void *)(*plVar4 + 0x158), (void *)plVar4);
  cocos2d_Size_Size((Size *)&local_108,pSVar5);
  fVar19 = local_108;
  if (local_108 < fStack_104) {
    fVar19 = fStack_104;
  }
  fVar16 = (fStack_104 - fVar19) * 0.5;
  fVar17 = (local_108 - fVar19) * 0.5;
  fVar18 = fVar19 + fVar16;
  if (param_3) {
    fVar10 = param_2 * 4.0;
    fVar9 = (param_2 + -0.6) / 0.39999998;
  }
  else {
    fVar10 = (param_2 + -0.6) / 0.39999998;
    fVar9 = param_2 * 4.0;
  }
  fVar11 = (float)NEON_fminnm(fVar10,0x3f800000);
  fVar13 = (param_2 + -0.3) / 0.7;
  fVar14 = (float)NEON_fminnm(fVar9,0x3f800000);
  fVar12 = (float)NEON_fminnm(fVar13,0x3f800000);
  fVar15 = 0.0;
  if (0.0 <= fVar10) {
    fVar15 = fVar11 * 255.0;
  }
  fVar10 = 0.0;
  if (0.0 <= fVar13) {
    fVar10 = fVar12 * 255.0;
  }
  uVar2 = (uchar)(param_1 >> 0x10);
  uVar3 = (uchar)(param_1 >> 8);
  fVar11 = 0.0;
  if (0.0 <= fVar9) {
    fVar11 = fVar14 * 255.0;
  }
  uVar6 = (uchar)param_1;
  local_100 = fVar17;
  fStack_fc = fVar18;
                    /* try { // try from 004a9ed4 to 004a9ee3 has its CatchHandler @ 004aa064 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_f8,uVar2,uVar3,uVar6,(uchar)(int)fVar11);
  fVar19 = fVar19 + fVar17;
  uStack_f4 = 0;
  uStack_f0 = 0;
  uVar7 = (uchar)(int)fVar10;
  local_ec = fVar19;
  fStack_e8 = fVar18;
                    /* try { // try from 004a9ef8 to 004a9f0b has its CatchHandler @ 004aa060 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_e4,uVar2,uVar3,uVar6,uVar7);
  local_e0 = 0;
  fStack_d8 = fVar17;
  fStack_d4 = fVar16;
                    /* try { // try from 004a9f1c to 004a9f2f has its CatchHandler @ 004aa05c */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_d0,uVar2,uVar3,uVar6,uVar7);
  uStack_cc = 0;
  uStack_c8 = 0;
  local_c4 = fVar19;
  fStack_c0 = fVar18;
                    /* try { // try from 004a9f3c to 004a9f4f has its CatchHandler @ 004aa058 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_bc,uVar2,uVar3,uVar6,uVar7);
  uStack_b8 = 0;
  uStack_b4 = 0;
  fStack_b0 = fVar17;
  fStack_ac = fVar16;
                    /* try { // try from 004a9f60 to 004a9f73 has its CatchHandler @ 004aa054 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_a8,uVar2,uVar3,uVar6,uVar7);
  local_a4 = 0;
  uStack_a0 = 0;
  fStack_9c = fVar19;
  fStack_98 = fVar16;
                    /* try { // try from 004a9f84 to 004a9f93 has its CatchHandler @ 004aa050 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_94,uVar2,uVar3,uVar6,(uchar)(int)fVar15);
  uStack_90 = 0;
  this_00 = (DrawNode *)(*(DrawNode **)self);
                    /* try { // try from 004a9f9c to 004a9fa7 has its CatchHandler @ 004aa04c */
  cocos2d_DrawNode_ensureCapacity(this_00,6);
  puVar8 = (undefined8 *)(*(long *)(((unsigned char *)this_00) + 0x2e0) + (long)*(int *)(((unsigned char *)this_00) + 0x2dc) * 0x14);
  *(ulong *)((long)puVar8 + 0x34) = CONCAT44(uStack_c8,uStack_cc);
  *(ulong *)((long)puVar8 + 0x2c) = CONCAT44(uStack_d0,fStack_d4);
  puVar8[3] = (undefined8)(CONCAT44(uStack_e4,fStack_e8));
  puVar8[2] = (undefined8)(CONCAT44(local_ec,uStack_f0));
  puVar8[5] = (undefined8)(CONCAT44(fStack_d4,fStack_d8));
  puVar8[4] = (undefined8)(local_e0);
  puVar8[1] = (undefined8)(CONCAT44(uStack_f4,uStack_f8));
  *puVar8 = (undefined8)(CONCAT44(fStack_fc,local_100));
  puVar8[0xe] = (undefined8)(uStack_90);
  puVar8[0xd] = (undefined8)(CONCAT44(uStack_94,fStack_98));
  *(ulong *)((long)puVar8 + 100) = CONCAT44(fStack_98,fStack_9c);
  *(ulong *)((long)puVar8 + 0x5c) = CONCAT44(uStack_a0,local_a4);
  *(ulong *)((long)puVar8 + 0x54) = CONCAT44(uStack_a8,fStack_ac);
  *(ulong *)((long)puVar8 + 0x4c) = CONCAT44(fStack_b0,uStack_b4);
  *(ulong *)((long)puVar8 + 0x44) = CONCAT44(uStack_b8,uStack_bc);
  *(ulong *)((long)puVar8 + 0x3c) = CONCAT44(fStack_c0,local_c4);
  ((unsigned char *)this_00)[0x420] = (unsigned char)0x1;
  *(int *)(((unsigned char *)this_00) + 0x2dc) = *(int *)(((unsigned char *)this_00) + 0x2dc) + 6;
  *(undefined4 *)(*(long *)((unsigned char *)self) + 0x438) = *(undefined4 *)(((unsigned char *)self) + 8);
  if (*(long *)(lVar1 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_LiteDraw_drawFadeSlant(0x3a9d74UL, (void *)static_cast<void (*)(LiteDraw *, uint, float, bool)>(&LiteDraw_drawFadeSlant));
