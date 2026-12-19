#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawTile @ 0x4a97d8

/* LiteDraw_drawTile(unsigned int, float, float, float, float) */

void __thiscall
LiteDraw_drawTile(LiteDraw *self,uint param_1,float param_2,float param_3,float param_4,
                  float param_5)

{
  long lVar1;
  alignas(8) unsigned char aCStack_78[0x10];
  float local_68;
  float fStack_64;
  float local_60;
  float fStack_5c;
  float local_58;
  float fStack_54;
  float local_50;
  float fStack_4c;
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  if ((param_1 & 0xff) != 0) {
    cocos2d_Color4F_Color4F((Color4F *)aCStack_78,(float)(param_1 >> 0x18) / 255.0,(float)(param_1 >> 0x10 & 0xff) / 255.0,
               (float)(param_1 >> 8 & 0xff) / 255.0,(float)(param_1 & 0xff) / 255.0);
                    /* try { // try from 004a9868 to 004a9877 has its CatchHandler @ 004a98b0 */
    local_68 = param_2;
    fStack_64 = param_3;
    local_60 = param_2 + param_4;
    fStack_5c = param_3;
    local_58 = param_2 + param_4;
    fStack_54 = param_3 + param_5;
    local_50 = param_2;
    fStack_4c = param_3 + param_5;
    cocos2d_DrawNode_drawSolidPoly(*(DrawNode **)self,(Vec2 *)&local_68,4,(Color4F *)aCStack_78);
  }
  *(undefined4 *)(*(long *)((unsigned char *)self) + 0x438) = *(undefined4 *)(((unsigned char *)self) + 8);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_LiteDraw_drawTile(0x3a97d8UL, (void *)static_cast<void (*)(LiteDraw *, uint, float, float, float, float)>(&LiteDraw_drawTile));
