#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawRect @ 0x7ef034

/* cocos2d_DrawNode_drawRect(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Vec2 const&,
   cocos2d::Vec2 const&, cocos2d::Color4F const&) */

void __thiscall
cocos2d_DrawNode_drawRect(DrawNode *self,Vec2 *param_1,Vec2 *param_2,Vec2 *param_3,Vec2 *param_4,Color4F *param_5)

{
  undefined8 local_50;
  undefined8 local_48;
  
  local_48 = *(undefined8 *)param_1;
  local_50 = *(undefined8 *)param_2;
                    /* try { // try from 007ef074 to 007ef083 has its CatchHandler @ 007ef114 */
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_48,(Vec2 *)&local_50,param_5);
  local_48 = *(undefined8 *)param_2;
  local_50 = *(undefined8 *)param_3;
                    /* try { // try from 007ef094 to 007ef0a7 has its CatchHandler @ 007ef110 */
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_48,(Vec2 *)&local_50,param_5);
  local_48 = *(undefined8 *)param_3;
  local_50 = *(undefined8 *)param_4;
                    /* try { // try from 007ef0b8 to 007ef0cb has its CatchHandler @ 007ef10c */
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_48,(Vec2 *)&local_50,param_5);
  local_48 = *(undefined8 *)param_4;
  local_50 = *(undefined8 *)param_1;
                    /* try { // try from 007ef0dc to 007ef0ef has its CatchHandler @ 007ef108 */
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_48,(Vec2 *)&local_50,param_5);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawRect(0x6ef034UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, Vec2 *, Vec2 *, Color4F *)>(&cocos2d_DrawNode_drawRect));
