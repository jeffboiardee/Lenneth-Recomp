#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawSolidCircle @ 0x7eff50

/* cocos2d_DrawNode_drawSolidCircle(cocos2d::Vec2 const&, float, float, unsigned int,
   cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawSolidCircle(DrawNode *self,Vec2 *param_1,float param_2,float param_3,uint param_4,Color4F *param_5)

{
  cocos2d_DrawNode_drawSolidCircle(self,param_1,param_2,param_3,param_4,1.0,1.0,param_5);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawSolidCircle(0x6eff50UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, float, float, uint, Color4F *)>(&cocos2d_DrawNode_drawSolidCircle));
