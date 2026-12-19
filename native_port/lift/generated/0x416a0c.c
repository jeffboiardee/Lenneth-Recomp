#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// visit @ 0x416a0c

/* VpspCocosDispFrameBufferSprite_visit(cocos2d::Renderer*, cocos2d::Mat4 const&, unsigned int) */

void __thiscall
VpspCocosDispFrameBufferSprite_visit(VpspCocosDispFrameBufferSprite *self,Renderer *param_1,Mat4 *param_2,uint param_3)

{
  long lVar1;
  long lVar2;
  float fVar3;
  float fVar4;
  alignas(8) unsigned char aSStack_60[0x8];
  alignas(8) unsigned char aRStack_58[0x10];
  long local_48;
  
  lVar1 = tpidr_el0;
  local_48 = *(long *)(lVar1 + 0x28);
  lVar2 = *(long *)lift_load(&PTR_g_vpsp_fb_info_00bc0fb0, 0, 8);
  fVar3 = (float)NEON_ucvtf(*(undefined4 *)(lVar2 + 0x18));
  if (*(float *)(((unsigned char *)self) + 0x3e0) == fVar3) {
    fVar4 = (float)NEON_ucvtf(*(undefined4 *)(lVar2 + 0x1c));
    if (*(float *)(((unsigned char *)self) + 0x3e4) == fVar4) goto LAB_00416ac4;
  }
  else {
    fVar4 = (float)NEON_ucvtf(*(undefined4 *)(lVar2 + 0x1c));
  }
  cocos2d_Size_Size((Size *)aSStack_60,fVar3,fVar4);
  cocos2d_Rect_Rect((Rect *)aRStack_58,((unsigned char *)self) + 0x3d8,(Size *)aSStack_60);
                    /* try { // try from 00416aa4 to 00416aaf has its CatchHandler @ 00416b04 */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x540), self,(Rect *)aRStack_58);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5a0), self,1);
LAB_00416ac4:
  cocos2d_Node_visit((Node *)self,param_1,param_2,param_3);
  if (*(long *)(lVar1 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_VpspCocosDispFrameBufferSprite_visit(0x316a0cUL, (void *)static_cast<void (*)(VpspCocosDispFrameBufferSprite *, Renderer *, Mat4 *, uint)>(&VpspCocosDispFrameBufferSprite_visit));
