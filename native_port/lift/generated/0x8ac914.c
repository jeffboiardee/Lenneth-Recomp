#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccCardinalSplineAt @ 0x8ac914

/* cocos2d_ccCardinalSplineAt(cocos2d::Vec2&, cocos2d::Vec2&, cocos2d::Vec2&, cocos2d::Vec2&,
   float, float) */

void __thiscall
cocos2d_ccCardinalSplineAt(cocos2d_Self *self,Vec2 *param_1,Vec2 *param_2,Vec2 *param_3,Vec2 *param_4,float param_5,
          float param_6)

{
  undefined8 *in_x8;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar3 = param_6 * param_6;
  fVar6 = fVar3 * param_6;
  fVar1 = (1.0 - param_5) * 0.5;
  fVar4 = fVar1 * (fVar6 - fVar3);
  fVar5 = fVar1 * (((fVar3 + fVar3) - fVar6) - param_6);
  fVar2 = fVar1 * (fVar3 - fVar6) + ((fVar6 + fVar6) - fVar3 * 3.0) + 1.0;
  fVar1 = (fVar3 * 3.0 - (fVar6 + fVar6)) + fVar1 * ((fVar6 - (fVar3 + fVar3)) + param_6);
  *in_x8 = CONCAT44(lift_f32hi((uint64_t)(*(undefined8 *)self)) * fVar5 +
                    lift_f32hi((uint64_t)(*(undefined8 *)param_1)) * fVar2 +
                    lift_f32hi((uint64_t)(*(undefined8 *)param_2)) * fVar1 +
                    lift_f32hi((uint64_t)(*(undefined8 *)param_3)) * fVar4,
                    lift_f32lo(*(undefined8 *)self) * fVar5 + lift_f32lo(*(undefined8 *)param_1) * fVar2 +
                    lift_f32lo(*(undefined8 *)param_2) * fVar1 + lift_f32lo(*(undefined8 *)param_3) * fVar4);
  return;
}


static lift_fn_register lift_reg_cocos2d_ccCardinalSplineAt(0x7ac914UL, (void *)static_cast<void (*)(cocos2d_Self *, Vec2 *, Vec2 *, Vec2 *, Vec2 *, float, float)>(&cocos2d_ccCardinalSplineAt));
