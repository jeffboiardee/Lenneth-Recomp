#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoly4PS @ 0x4a99cc

/* LiteDraw_drawPoly4PS(unsigned int, float, float, float, float, float, float, float, float) */

void __thiscall
LiteDraw_drawPoly4PS(LiteDraw *self,uint param_1,float param_2,float param_3,float param_4,float param_5,
          float param_6,float param_7,float param_8,float param_9)

{
  long lVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float local_e8;
  float fStack_e4;
  float local_e0;
  float fStack_dc;
  float local_d8;
  float fStack_d4;
  float local_d0;
  float fStack_cc;
  alignas(8) unsigned char aCStack_c8[0x10];
  float local_b8;
  float fStack_b4;
  float local_b0;
  float fStack_ac;
  float local_a8;
  float fStack_a4;
  float local_a0;
  float fStack_9c;
  long local_98;
  
  lVar1 = tpidr_el0;
  local_98 = *(long *)(lVar1 + 0x28);
  local_e8 = param_9;
  fStack_e4 = param_8;
  local_e0 = param_7;
  fStack_dc = param_6;
  local_d8 = param_5;
  fStack_d4 = param_4;
  local_d0 = param_3;
  fStack_cc = param_2;
  xpLibgpu_Ps1ToCocosPosXY(param_2,param_3,&fStack_cc,&local_d0);
  xpLibgpu_Ps1ToCocosPosXY(param_4,param_5,&fStack_d4,&local_d8);
  xpLibgpu_Ps1ToCocosPosXY(param_6,param_7,&fStack_dc,&local_e0);
  xpLibgpu_Ps1ToCocosPosXY(param_8,param_9,&fStack_e4,&local_e8);
  fVar9 = fStack_cc;
  fVar8 = local_d0;
  fVar7 = fStack_d4;
  fVar6 = local_d8;
  fVar5 = fStack_dc;
  fVar4 = local_e0;
  fVar3 = fStack_e4;
  fVar2 = local_e8;
  if ((param_1 & 0xff) != 0) {
    cocos2d_Color4F_Color4F((Color4F *)aCStack_c8,(float)(param_1 >> 0x18) / 255.0,(float)(param_1 >> 0x10 & 0xff) / 255.0,
               (float)(param_1 >> 8 & 0xff) / 255.0,(float)(param_1 & 0xff) / 255.0);
    local_b8 = fVar9;
    fStack_b4 = fVar8;
    local_b0 = fVar7;
    fStack_ac = fVar6;
    local_a0 = fVar5;
    fStack_9c = fVar4;
    local_a8 = fVar3;
    fStack_a4 = fVar2;
                    /* try { // try from 004a9aec to 004a9afb has its CatchHandler @ 004a9b48 */
    cocos2d_DrawNode_drawSolidPoly(*(DrawNode **)self,(Vec2 *)&local_b8,4,(Color4F *)aCStack_c8);
  }
  *(undefined4 *)(*(long *)((unsigned char *)self) + 0x438) = *(undefined4 *)(((unsigned char *)self) + 8);
  if (*(long *)(lVar1 + 0x28) != local_98) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_LiteDraw_drawPoly4PS(0x3a99ccUL, (void *)static_cast<void (*)(LiteDraw *, uint, float, float, float, float, float, float, float, float)>(&LiteDraw_drawPoly4PS));
