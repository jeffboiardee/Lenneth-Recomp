#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawCatmullRom @ 0x7eedbc

/* cocos2d_DrawNode_drawCatmullRom(cocos2d::PointArray*, unsigned int, cocos2d::Color4F const&) */

/* NOTE: hand-fixed: member function (x0 = this); tail call drawCardinalSpline(this, points, 0.5, segments, color) */
void cocos2d_DrawNode_drawCatmullRom(DrawNode *self,PointArray *param_1,uint param_2,Color4F *param_3)

{
  cocos2d_DrawNode_drawCardinalSpline(self,param_1,0.5,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawCatmullRom(0x6eedbcUL, (void *)static_cast<void (*)(DrawNode *, PointArray *, uint, Color4F *)>(&cocos2d_DrawNode_drawCatmullRom));
