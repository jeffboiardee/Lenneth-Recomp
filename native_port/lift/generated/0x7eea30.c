#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawCubicBezier @ 0x7eea30

/* cocos2d_DrawNode_drawCubicBezier(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Vec2
   const&, cocos2d::Vec2 const&, unsigned int, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawCubicBezier(DrawNode *self,Vec2 *param_1,Vec2 *param_2,Vec2 *param_3,Vec2 *param_4,uint param_5,
          Color4F *param_6)

{
  uint uVar1;
  ulong *puVar2;
  float fVar3;
  size_t __n;
  ulong *__s;
  ulong uVar4;
  ulong uVar5;
  ulong *puVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  float fVar15;
  
  uVar1 = param_5 + 1;
  __n = (ulong)uVar1 * 8;
  puVar2 = (ulong *)(operator_new__(__n + 8,(nothrow_t *)PTR_nothrow_00bc58f0));
  if (puVar2 == (ulong *)0x0) {
    return;
  }
  __s = (ulong *)(puVar2 + 1);
  *puVar2 = (ulong)uVar1;
  if ((uVar1 == 0) || (memset(__s,0,__n), param_5 != 0)) {
    uVar12 = *(undefined8 *)param_1;
    uVar13 = *(undefined8 *)param_2;
    uVar14 = *(undefined8 *)param_3;
    uVar4 = (ulong)param_5;
    fVar15 = 0.0;
    fVar3 = lift_f32lo(*(undefined8 *)param_4);
    fVar9 = lift_f32hi((uint64_t)(*(undefined8 *)param_4));
    uVar5 = uVar4;
    puVar6 = (ulong *)(__s);
    do {
      fVar11 = 1.0 - fVar15;
      fVar7 = powf(fVar11,3.0);
      fVar8 = fVar15 * fVar11 * fVar11 * 3.0;
      fVar11 = fVar15 * fVar15 * fVar11 * 3.0;
      fVar10 = fVar15 * fVar15 * fVar15;
      uVar5 = uVar5 - 1;
      *puVar6 = CONCAT44(lift_f32hi((uint64_t)(uVar12)) * fVar7 +
                         lift_f32hi((uint64_t)(uVar13)) * fVar8 +
                         lift_f32hi((uint64_t)(uVar14)) * fVar11 + fVar9 * fVar10,
                         lift_f32lo((uint64_t)(uVar12)) * fVar7 + lift_f32lo((uint64_t)(uVar13)) * fVar8 + lift_f32lo((uint64_t)(uVar14)) * fVar11 +
                         fVar3 * fVar10);
      fVar15 = 1.0 / (float)param_5 + fVar15;
      puVar6 = (ulong *)(puVar6 + 1);
    } while (uVar5 != 0);
  }
  else {
    fVar3 = *(float *)param_4;
    fVar9 = *(float *)(((unsigned char *)param_4) + 4);
    uVar4 = 0;
  }
  *(float *)(__s + uVar4) = fVar3;
  *(float *)((long)(__s + uVar4) + 4) = fVar9;
  cocos2d_DrawNode_drawPoly(self,(Vec2 *)__s,uVar1,false,param_6);
  operator_delete__(puVar2);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawCubicBezier(0x6eea30UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, Vec2 *, Vec2 *, uint, Color4F *)>(&cocos2d_DrawNode_drawCubicBezier));
