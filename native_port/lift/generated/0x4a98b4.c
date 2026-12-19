#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoly4 @ 0x4a98b4

/* LiteDraw_drawPoly4(unsigned int, float, float, float, float, float, float, float, float) */

void __thiscall
LiteDraw_drawPoly4(LiteDraw *self,uint param_1,float param_2,float param_3,float param_4,
                   float param_5,float param_6,float param_7,float param_8,float param_9)

{
  long lVar1;
  alignas(8) unsigned char aCStack_98[0x10];
  float local_88;
  float fStack_84;
  float local_80;
  float fStack_7c;
  float local_78;
  float fStack_74;
  float local_70;
  float fStack_6c;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  if ((param_1 & 0xff) != 0) {
    cocos2d_Color4F_Color4F((Color4F *)aCStack_98,(float)(param_1 >> 0x18) / 255.0,(float)(param_1 >> 0x10 & 0xff) / 255.0,
               (float)(param_1 >> 8 & 0xff) / 255.0,(float)(param_1 & 0xff) / 255.0);
                    /* try { // try from 004a995c to 004a996b has its CatchHandler @ 004a99ac */
    local_88 = param_2;
    fStack_84 = param_3;
    local_80 = param_4;
    fStack_7c = param_5;
    local_78 = param_8;
    fStack_74 = param_9;
    local_70 = param_6;
    fStack_6c = param_7;
    cocos2d_DrawNode_drawSolidPoly(*(DrawNode **)self,(Vec2 *)&local_88,4,(Color4F *)aCStack_98);
  }
  *(undefined4 *)(*(long *)((unsigned char *)self) + 0x438) = *(undefined4 *)(((unsigned char *)self) + 8);
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_LiteDraw_drawPoly4(0x3a98b4UL, (void *)static_cast<void (*)(LiteDraw *, uint, float, float, float, float, float, float, float, float)>(&LiteDraw_drawPoly4));
