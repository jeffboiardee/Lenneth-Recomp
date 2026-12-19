#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawQuadBezier @ 0x7ee8ec

/* cocos2d_DrawNode_drawQuadBezier(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Vec2
   const&, unsigned int, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawQuadBezier(DrawNode *self,Vec2 *param_1,Vec2 *param_2,Vec2 *param_3,uint param_4,Color4F *param_5)

{
  uint uVar1;
  ulong *puVar2;
  ulong uVar3;
  ulong uVar4;
  ulong *puVar5;
  ulong *__s;
  size_t __n;
  undefined8 uVar6;
  undefined8 uVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  
  uVar1 = param_4 + 1;
  __n = (ulong)uVar1 * 8;
  puVar2 = (ulong *)(operator_new__(__n + 8,(nothrow_t *)PTR_nothrow_00bc58f0));
  if (puVar2 == (ulong *)0x0) {
    return;
  }
  __s = (ulong *)(puVar2 + 1);
  *puVar2 = (ulong)uVar1;
  if ((uVar1 == 0) || (memset(__s,0,__n), param_4 != 0)) {
    uVar6 = *(undefined8 *)param_1;
    uVar7 = *(undefined8 *)param_2;
    uVar3 = (ulong)param_4;
    fVar8 = lift_f32lo(*(undefined8 *)param_3);
    fVar9 = lift_f32hi((uint64_t)(*(undefined8 *)param_3));
    fVar10 = 0.0;
    uVar4 = uVar3;
    puVar5 = (ulong *)(__s);
    do {
      fVar11 = 1.0 - fVar10;
      fVar12 = fVar10 * (fVar11 + fVar11);
      uVar4 = uVar4 - 1;
      *puVar5 = CONCAT44(lift_f32hi((uint64_t)(uVar6)) * fVar11 * fVar11 +
                         lift_f32hi((uint64_t)(uVar7)) * fVar12 + fVar9 * fVar10 * fVar10,
                         lift_f32lo((uint64_t)(uVar6)) * fVar11 * fVar11 + lift_f32lo((uint64_t)(uVar7)) * fVar12 +
                         fVar8 * fVar10 * fVar10);
      fVar10 = 1.0 / (float)param_4 + fVar10;
      puVar5 = (ulong *)(puVar5 + 1);
    } while (uVar4 != 0);
  }
  else {
    fVar8 = *(float *)param_3;
    fVar9 = *(float *)(((unsigned char *)param_3) + 4);
    uVar3 = 0;
  }
  *(float *)(__s + uVar3) = fVar8;
  *(float *)((long)(__s + uVar3) + 4) = fVar9;
  cocos2d_DrawNode_drawPoly(self,(Vec2 *)__s,uVar1,false,param_5);
  operator_delete__(puVar2);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawQuadBezier(0x6ee8ecUL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, Vec2 *, uint, Color4F *)>(&cocos2d_DrawNode_drawQuadBezier));
