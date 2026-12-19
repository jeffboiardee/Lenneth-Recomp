#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawDot @ 0x7eedc4

/* cocos2d_DrawNode_drawDot(cocos2d::Vec2 const&, float, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawDot(DrawNode *self,Vec2 *param_1,float param_2,Color4F *param_3)

{
  int iVar1;
  long lVar2;
  void *pvVar3;
  int iVar4;
  float *pfVar5;
  float fVar6;
  undefined8 uVar7;
  float fVar8;
  undefined4 uStack_b0;
  undefined4 local_ac;
  float fStack_a8;
  float local_a0;
  float fStack_9c;
  undefined4 uStack_98;
  undefined4 local_94;
  float fStack_90;
  float local_88;
  float fStack_84;
  undefined4 uStack_80;
  undefined4 local_7c;
  float fStack_78;
  float local_70;
  float fStack_6c;
  undefined4 uStack_68;
  undefined4 local_64;
  float fStack_60;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  iVar1 = *(int *)(((unsigned char *)self) + 0x2d8);
  if (iVar1 < *(int *)(((unsigned char *)self) + 0x2dc) + 6) {
    iVar4 = iVar1;
    if (iVar1 < 7) {
      iVar4 = 6;
    }
    *(int *)(((unsigned char *)self) + 0x2d8) = iVar4 + iVar1;
    pvVar3 = realloc(*(void **)(((unsigned char *)self) + 0x2e0),(long)(iVar4 + iVar1) * 0x14);
    *(void **)(((unsigned char *)self) + 0x2e0) = pvVar3;
  }
  local_70 = lift_f32lo(*(undefined8 *)param_1) - param_2;
  fStack_6c = lift_f32hi((uint64_t)(*(undefined8 *)param_1)) - param_2;
                    /* try { // try from 007eee54 to 007eee5b has its CatchHandler @ 007ef030 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_68,param_3);
  uVar7 = (decltype(uVar7))NEON_fmov(0xbf800000,4);
  local_64 = (undefined4)uVar7;
  fStack_60 = lift_f32hi((uint64_t)(uVar7));
  local_88 = *(float *)param_1 - param_2;
  fStack_84 = *(float *)(((unsigned char *)param_1) + 4) + param_2;
                    /* try { // try from 007eee84 to 007eee8b has its CatchHandler @ 007ef02c */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_80,param_3);
  local_7c = (undefined4)DAT_00a047c8;
  fStack_78 = (float)(*(ulong *)DAT_00a047c8 >> 0x20);
  local_a0 = lift_f32lo(*(undefined8 *)((unsigned char *)param_1)) + param_2;
  fStack_9c = lift_f32hi((uint64_t)(*(undefined8 *)param_1)) + param_2;
                    /* try { // try from 007eeeac to 007eeeb3 has its CatchHandler @ 007ef028 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_98,param_3);
  uVar7 = (decltype(uVar7))NEON_fmov(0x3f800000,4);
  local_94 = (undefined4)uVar7;
  fStack_90 = lift_f32hi((uint64_t)(uVar7));
  fVar6 = *(float *)param_1;
  fVar8 = *(float *)(((unsigned char *)param_1) + 4);
                    /* try { // try from 007eeed8 to 007eeedf has its CatchHandler @ 007ef024 */
  cocos2d_Color4B_Color4B((Color4B *)&uStack_b0,param_3);
  local_ac = (undefined4)DAT_00a047d0;
  fStack_a8 = (float)(*(ulong *)DAT_00a047d0 >> 0x20);
  pfVar5 = (float *)(*(long *)(((unsigned char *)self) + 0x2e0) + (long)*(int *)(((unsigned char *)self) + 0x2dc) * 0x14);
  *pfVar5 = local_70;
  pfVar5[1] = fStack_6c;
  *(ulong *)(pfVar5 + 5) = CONCAT44(fStack_84,local_88);
  pfVar5[4] = fStack_60;
  *(ulong *)(pfVar5 + 2) = CONCAT44(local_64,uStack_68);
  pfVar5[10] = local_a0;
  pfVar5[0xb] = fStack_9c;
  *(ulong *)(pfVar5 + 7) = CONCAT44(local_7c,uStack_80);
  pfVar5[9] = fStack_78;
  pfVar5[0xf] = local_70;
  pfVar5[0x10] = fStack_6c;
  *(ulong *)(pfVar5 + 0xc) = CONCAT44(local_94,uStack_98);
  pfVar5[0xe] = fStack_90;
  pfVar5[0x14] = local_a0;
  pfVar5[0x15] = fStack_9c;
  *(ulong *)(pfVar5 + 0x11) = CONCAT44(local_64,uStack_68);
  pfVar5[0x13] = fStack_60;
  *(ulong *)(pfVar5 + 0x19) = CONCAT44(fVar8 - param_2,fVar6 + param_2);
  pfVar5[0x18] = fStack_90;
  *(ulong *)(pfVar5 + 0x16) = CONCAT44(local_94,uStack_98);
  pfVar5[0x1d] = fStack_a8;
  *(ulong *)(pfVar5 + 0x1b) = CONCAT44(local_ac,uStack_b0);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x420) = 0x1;
  *(int *)(((unsigned char *)self) + 0x2dc) = *(int *)(((unsigned char *)self) + 0x2dc) + 6;
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawDot(0x6eedc4UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, float, Color4F *)>(&cocos2d_DrawNode_drawDot));
