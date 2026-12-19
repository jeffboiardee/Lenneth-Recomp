#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// offScreenRenderingEnable @ 0x409ab0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_Player_offScreenRenderingEnable(bool, float, float, float, float) */

void __thiscall
ss_Player_offScreenRenderingEnable(Player *self,bool param_1,float param_2,float param_3,float param_4,float param_5)

{
  long lVar1;
  long *plVar2;
  RenderTexture *this_00;
  ulong uVar3;
  Texture2D *this_01;
  undefined8 local_70;
  undefined8 uStack_68;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x518) != 0) {
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x1798));
    if (plVar2 != (long *)0x0) {
      lift_icall((void *)(*plVar2 + 0x268), plVar2,1);
      *(undefined8 *)(((unsigned char *)self) + 0x1798) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x17a0) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x17a8) = 0;
    }
    if (param_1) {
      if (param_2 == 0.0) {
        param_2 = (float)(int)*(short *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30) + 0x1a);
      }
      if (param_3 == 0.0) {
        param_3 = (float)(int)*(short *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30) + 0x1c);
      }
      if (param_4 == -1000.0) {
        param_4 = *(float *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30) + 0x20);
      }
      if (param_5 == -1000.0) {
        param_5 = *(float *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30) + 0x24);
      }
      *(float *)(((unsigned char *)self) + 0x17a0) = param_2;
      *(float *)(((unsigned char *)self) + 0x17a4) = param_3;
      *(float *)(((unsigned char *)self) + 0x17a8) = param_4;
      *(float *)(((unsigned char *)self) + 0x17ac) = param_5;
      this_00 = (RenderTexture *)(lift_new(0x680));
      if (this_00 != (RenderTexture *)0x0) {
        memset(this_00,0,0x680);
                    /* try { // try from 00409bcc to 00409bd3 has its CatchHandler @ 00409ca0 */
        cocos2d_RenderTexture_RenderTexture(this_00);
        *(undefined **)this_00 = (*(unsigned char **)&PTR_vtable_00bc4920) + 0x10;
        uVar3 = (decltype(uVar3))cocos2d_RenderTexture_initWithWidthAndHeight(this_00,(int)param_2,(int)param_3,2,0);
        if ((uVar3 & 1) == 0) {
          lift_icall((void *)(*(long *)((unsigned char *)this_00) + 8), this_00);
          this_00 = (RenderTexture *)0x0;
        }
        else {
          cocos2d_Ref_autorelease((Ref *)this_00);
        }
      }
      uStack_68 = (decltype(uStack_68))lift_load(&_UNK_009c93b8, 0, 8);
      local_70 = (decltype(local_70))lift_load(&_DAT_009c93b0, 0, 8);
      *(RenderTexture **)(((unsigned char *)self) + 0x1798) = this_00;
      this_01 = (Texture2D *)lift_icall((void *)(**(long **)(((unsigned char *)this_00) + 0x348) + 0x538), *(long **)(((unsigned char *)this_00) + 0x348));
      cocos2d_Texture2D_setTexParameters(this_01,(_TexParams *)&local_70);
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,*(undefined8 *)(((unsigned char *)self) + 0x1798));
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x1798) + 0x160), *(long **)(((unsigned char *)self) + 0x1798),1);
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_offScreenRenderingEnable(0x309ab0UL, (void *)static_cast<void (*)(Player *, bool, float, float, float, float)>(&ss_Player_offScreenRenderingEnable));
