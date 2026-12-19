#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawRect @ 0x7ee4a8

/* cocos2d_DrawNode_drawRect(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Color4F const&)
    */

void __thiscall
cocos2d_DrawNode_drawRect(DrawNode *self,Vec2 *param_1,Vec2 *param_2,Color4F *param_3)

{
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  
  local_38 = *(undefined4 *)param_1;
  uStack_3c = *(undefined4 *)(((unsigned char *)param_1) + 4);
  local_40 = *(undefined4 *)param_2;
                    /* try { // try from 007ee4dc to 007ee4e7 has its CatchHandler @ 007ee57c */
  uStack_34 = uStack_3c;
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_38,(Vec2 *)&local_40,param_3);
  uStack_34 = *(undefined4 *)(((unsigned char *)param_1) + 4);
  local_40 = *(undefined4 *)param_2;
  uStack_3c = *(undefined4 *)(((unsigned char *)param_2) + 4);
                    /* try { // try from 007ee4fc to 007ee50f has its CatchHandler @ 007ee578 */
  local_38 = local_40;
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_38,(Vec2 *)&local_40,param_3);
  local_38 = *(undefined4 *)param_2;
  uStack_3c = *(undefined4 *)(((unsigned char *)param_2) + 4);
  local_40 = *(undefined4 *)param_1;
                    /* try { // try from 007ee520 to 007ee533 has its CatchHandler @ 007ee574 */
  uStack_34 = uStack_3c;
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_38,(Vec2 *)&local_40,param_3);
  uStack_34 = *(undefined4 *)(((unsigned char *)param_2) + 4);
  local_40 = *(undefined4 *)param_1;
  uStack_3c = *(undefined4 *)(((unsigned char *)param_1) + 4);
                    /* try { // try from 007ee548 to 007ee55b has its CatchHandler @ 007ee570 */
  local_38 = local_40;
  cocos2d_DrawNode_drawLine(self,(Vec2 *)&local_38,(Vec2 *)&local_40,param_3);
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawRect(0x6ee4a8UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, Color4F *)>(&cocos2d_DrawNode_drawRect));
