#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoly3 @ 0x4a9b4c

/* LiteDraw_drawPoly3(unsigned int, float, float, float, float, float, float) */

void __thiscall
LiteDraw_drawPoly3(LiteDraw *self,uint param_1,float param_2,float param_3,float param_4,
                   float param_5,float param_6,float param_7)

{
  long lVar1;
  alignas(8) unsigned char aCStack_80[0x10];
  float local_70;
  float fStack_6c;
  float local_68;
  float fStack_64;
  float local_60;
  float fStack_5c;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  cocos2d_Color4F_Color4F((Color4F *)aCStack_80,(float)(param_1 >> 0x18) / 255.0,(float)(param_1 >> 0x10 & 0xff) / 255.0,
             (float)(param_1 >> 8 & 0xff) / 255.0,(float)(param_1 & 0xff) / 255.0);
                    /* try { // try from 004a9be0 to 004a9bef has its CatchHandler @ 004a9c2c */
  local_70 = param_2;
  fStack_6c = param_3;
  local_68 = param_4;
  fStack_64 = param_5;
  local_60 = param_6;
  fStack_5c = param_7;
  cocos2d_DrawNode_drawSolidPoly(*(DrawNode **)self,(Vec2 *)&local_70,3,(Color4F *)aCStack_80);
  *(undefined4 *)(*(long *)((unsigned char *)self) + 0x438) = *(undefined4 *)(((unsigned char *)self) + 8);
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_LiteDraw_drawPoly3(0x3a9b4cUL, (void *)static_cast<void (*)(LiteDraw *, uint, float, float, float, float, float, float)>(&LiteDraw_drawPoly3));
