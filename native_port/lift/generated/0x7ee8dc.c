#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawCircle @ 0x7ee8dc

/* cocos2d_DrawNode_drawCircle(cocos2d::Vec2 const&, float, float, unsigned int, bool,
   cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawCircle(DrawNode *self,Vec2 *param_1,float param_2,float param_3,uint param_4,bool param_5,
          Color4F *param_6)

{
  cocos2d_DrawNode_drawCircle(self,param_1,param_2,param_3,param_4,param_5,1.0,1.0,param_6);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawCircle(0x6ee8dcUL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, float, float, uint, bool, Color4F *)>(&cocos2d_DrawNode_drawCircle));
