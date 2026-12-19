#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawSolidRect @ 0x7efb00

/* cocos2d_DrawNode_drawSolidRect(cocos2d::Vec2 const&, cocos2d::Vec2 const&, cocos2d::Color4F
   const&) */

void __thiscall
cocos2d_DrawNode_drawSolidRect(DrawNode *self,Vec2 *param_1,Vec2 *param_2,Color4F *param_3)

{
  long lVar1;
  alignas(8) unsigned char aCStack_68[0x10];
  undefined4 local_58;
  undefined4 uStack_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  undefined4 uStack_40;
  undefined4 local_3c;
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  local_58 = *(undefined4 *)param_1;
  uStack_54 = *(undefined4 *)(((unsigned char *)param_1) + 4);
  local_50 = *(undefined4 *)param_2;
  local_44 = *(undefined4 *)(((unsigned char *)param_2) + 4);
                    /* try { // try from 007efb48 to 007efb7b has its CatchHandler @ 007efba4 */
  local_4c = uStack_54;
  uStack_48 = local_50;
  uStack_40 = local_58;
  local_3c = local_44;
  cocos2d_Color4F_Color4F((Color4F *)aCStack_68,0.0,0.0,0.0,0.0);
  cocos2d_DrawNode_drawPolygon(self,(Vec2 *)&local_58,4,param_3,0.0,(Color4F *)aCStack_68);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_DrawNode_drawSolidRect(0x6efb00UL, (void *)static_cast<void (*)(DrawNode *, Vec2 *, Vec2 *, Color4F *)>(&cocos2d_DrawNode_drawSolidRect));
