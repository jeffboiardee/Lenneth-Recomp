#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawQuadraticBezier @ 0x7f0064

/* cocos2d_DrawNode_drawQuadraticBezier(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Vec2
   const&, unsigned int, cocos2d::Color4F const&) */

void cocos2d_DrawNode_drawQuadraticBezier(Vec2 *param_1,Vec2 *param_2,Vec2 *param_3,uint param_4,Color4F *param_5)

{
  lift_icall((void *)&PTR_drawQuadBezier_00bb3ec8, param_1, param_2, param_3, param_4, param_5);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawQuadraticBezier(0x6f0064UL, (void *)static_cast<void (*)(Vec2 *, Vec2 *, Vec2 *, uint, Color4F *)>(&cocos2d_DrawNode_drawQuadraticBezier));
