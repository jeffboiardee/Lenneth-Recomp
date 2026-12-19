#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawCardinalSpline @ 0x7eebec

/* cocos2d_DrawNode_drawCardinalSpline(cocos2d::PointArray*, float, unsigned int, cocos2d::Color4F
   const&) */

void __thiscall
cocos2d_DrawNode_drawCardinalSpline(DrawNode *self,PointArray *param_1,float param_2,uint param_3,Color4F *param_4)

{
  uint uVar1;
  long lVar2;
  ulong *puVar3;
  long lVar4;
  Vec2 *in_x4;
  ulong uVar5;
  ulong *__s;
  ulong uVar6;
  float fVar7;
  float fVar8;
  ulong local_b0;
  alignas(8) unsigned char aVStack_a8[0x8];
  alignas(8) unsigned char aVStack_a0[0x8];
  alignas(8) unsigned char aVStack_98[0x8];
  cocos2d acStack_90 [8];
  long local_88;
  
  lVar2 = tpidr_el0;
  local_88 = *(long *)(lVar2 + 0x28);
  uVar1 = param_3 + 1;
  uVar5 = (ulong)uVar1;
  puVar3 = (ulong *)(operator_new__(uVar5 * 8 + 8,(nothrow_t *)PTR_nothrow_00bc58f0));
  if (puVar3 != (ulong *)0x0) {
    __s = (ulong *)(puVar3 + 1);
    *puVar3 = uVar5;
    if (uVar1 == 0) {
      cocos2d_PointArray_count(param_1);
    }
    else {
      memset(__s,0,uVar5 * 8);
      lVar4 = (decltype(lVar4))cocos2d_PointArray_count(param_1);
      uVar6 = 0;
      fVar8 = 1.0 / (float)lVar4;
      do {
        fVar7 = (float)(uVar6 & 0xffffffff) / (float)param_3;
        if (fVar7 == 1.0) {
          lVar4 = (decltype(lVar4))cocos2d_PointArray_count(param_1);
          lVar4 = lVar4 + -1;
          fVar7 = 1.0;
        }
        else {
          lVar4 = (long)(fVar7 / fVar8);
          fVar7 = (fVar7 - fVar8 * (float)lVar4) / fVar8;
        }
        cocos2d_PointArray_getControlPointAtIndex(param_1,lVar4 + -1);
                    /* try { // try from 007eecdc to 007eeceb has its CatchHandler @ 007eedb8 */
        cocos2d_PointArray_getControlPointAtIndex(param_1,lVar4);
                    /* try { // try from 007eecf0 to 007eecfb has its CatchHandler @ 007eedb4 */
        cocos2d_PointArray_getControlPointAtIndex(param_1,lVar4 + 1);
                    /* try { // try from 007eed00 to 007eed0b has its CatchHandler @ 007eedb0 */
        cocos2d_PointArray_getControlPointAtIndex(param_1,lVar4 + 2);
                    /* try { // try from 007eed0c to 007eed2b has its CatchHandler @ 007eedac */
        cocos2d_ccCardinalSplineAt(acStack_90,(Vec2 *)aVStack_98,(Vec2 *)aVStack_a0,(Vec2 *)aVStack_a8,in_x4,param_2,fVar7);
        __s[uVar6] = local_b0;
        uVar6 = uVar6 + 1;
      } while (uVar5 != uVar6);
    }
    cocos2d_DrawNode_drawPoly(self,(Vec2 *)__s,uVar1,false,param_4);
    operator_delete__(puVar3);
  }
  if (*(long *)(lVar2 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_DrawNode_drawCardinalSpline_6eebec(0x6eebecUL, (void *)static_cast<void (*)(DrawNode *, PointArray *, float, uint, Color4F *)>(&cocos2d_DrawNode_drawCardinalSpline));
