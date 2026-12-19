#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawCircle @ 0x7ee764

/* cocos2d_DrawNode_drawCircle(cocos2d::Vec2 const&, float, float, unsigned int, bool, float,
   float, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawCircle(DrawNode *self,Vec2 *param_1,float param_2,float param_3,uint param_4,bool param_5,
          float param_6,float param_7,Color4F *param_8)

{
  float *pfVar1;
  uint uVar2;
  ulong *puVar3;
  uint uVar4;
  ulong *__s;
  size_t __n;
  ulong uVar5;
  float fVar6;
  float fVar7;
  float local_58;
  float local_54;
  
  uVar2 = param_4 + 2;
  __n = (ulong)uVar2 * 8;
  puVar3 = (ulong *)(operator_new__(__n + 8,(nothrow_t *)PTR_nothrow_00bc58f0));
  if (puVar3 == (ulong *)0x0) {
    return;
  }
  __s = (ulong *)(puVar3 + 1);
  *puVar3 = (ulong)uVar2;
  if (uVar2 != 0) {
    memset(__s,0,__n);
  }
  fVar6 = *(float *)param_1;
  fVar7 = *(float *)(((unsigned char *)param_1) + 4);
  uVar5 = 0;
  do {
    sincosf((6.2831855 / (float)param_4) * lift_f32lo((uint64_t)(uVar5)) + param_3,&local_54,&local_58);
    pfVar1 = (float *)(__s + uVar5);
    uVar4 = (int)uVar5 + 1;
    uVar5 = (ulong)uVar4;
    *pfVar1 = local_58 * param_2 * param_6 + fVar6;
    pfVar1[1] = local_54 * param_2 * param_7 + fVar7;
  } while (uVar4 <= param_4);
  uVar4 = param_4 + 1;
  if (param_5) {
    *(float *)(__s + (param_4 + 1)) = fVar6;
    *(float *)((long)(__s + (param_4 + 1)) + 4) = fVar7;
    uVar4 = uVar2;
  }
  cocos2d_DrawNode_drawPoly(self,(Vec2 *)__s,uVar4,true,param_8);
  operator_delete__(puVar3);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawCircle(0x6ee764UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, float, float, uint, bool, float, float, Color4F *)>(&cocos2d_DrawNode_drawCircle));
