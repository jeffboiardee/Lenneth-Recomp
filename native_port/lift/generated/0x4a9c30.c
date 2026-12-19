#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPoly3PS @ 0x4a9c30

/* LiteDraw_drawPoly3PS(unsigned int, float, float, float, float, float, float) */

void __thiscall
LiteDraw_drawPoly3PS(LiteDraw *self,uint param_1,float param_2,float param_3,float param_4,float param_5,
          float param_6,float param_7)

{
  long lVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float local_c8;
  float fStack_c4;
  float local_c0;
  float fStack_bc;
  float local_b8;
  float fStack_b4;
  alignas(8) unsigned char aCStack_b0[0x10];
  float local_a0;
  float fStack_9c;
  float local_98;
  float fStack_94;
  float local_90;
  float fStack_8c;
  long local_88;
  
  lVar1 = tpidr_el0;
  local_88 = *(long *)(lVar1 + 0x28);
  local_c8 = param_7;
  fStack_c4 = param_6;
  local_c0 = param_5;
  fStack_bc = param_4;
  local_b8 = param_3;
  fStack_b4 = param_2;
  xpLibgpu_Ps1ToCocosPosXY(param_2,param_3,&fStack_b4,&local_b8);
  xpLibgpu_Ps1ToCocosPosXY(param_4,param_5,&fStack_bc,&local_c0);
  xpLibgpu_Ps1ToCocosPosXY(param_6,param_7,&fStack_c4,&local_c8);
  fVar7 = fStack_b4;
  fVar6 = local_b8;
  fVar5 = fStack_bc;
  fVar4 = local_c0;
  fVar3 = fStack_c4;
  fVar2 = local_c8;
  cocos2d_Color4F_Color4F((Color4F *)aCStack_b0,(float)(param_1 >> 0x18) / 255.0,(float)(param_1 >> 0x10 & 0xff) / 255.0,
             (float)(param_1 >> 8 & 0xff) / 255.0,(float)(param_1 & 0xff) / 255.0);
  local_a0 = fVar7;
  fStack_9c = fVar6;
  local_98 = fVar5;
  fStack_94 = fVar4;
  local_90 = fVar3;
  fStack_8c = fVar2;
                    /* try { // try from 004a9d18 to 004a9d27 has its CatchHandler @ 004a9d70 */
  cocos2d_DrawNode_drawSolidPoly(*(DrawNode **)self,(Vec2 *)&local_a0,3,(Color4F *)aCStack_b0);
  *(undefined4 *)(*(long *)((unsigned char *)self) + 0x438) = *(undefined4 *)(((unsigned char *)self) + 8);
  if (*(long *)(lVar1 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_LiteDraw_drawPoly3PS(0x3a9c30UL, (void *)static_cast<void (*)(LiteDraw *, uint, float, float, float, float, float, float)>(&LiteDraw_drawPoly3PS));
