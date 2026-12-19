#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004b6af8(long *param_1,long *param_2) LIFT_C_LABEL("FUN_004b6af8");
// draw @ 0x811668

/* cocos2d_RenderTexture_draw(cocos2d::Renderer*, cocos2d::Mat4 const&, unsigned int) */

void __thiscall
cocos2d_RenderTexture_draw(RenderTexture *self,Renderer *param_1,Mat4 *param_2,uint param_3)

{
  long *plVar1;
  long *plVar2;
  long lVar3;
  long *plVar4;
  code *pcVar5;
  undefined *local_90;
  undefined *local_88;
  undefined8 uStack_80;
  RenderTexture *local_78;
  long *local_70;
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  if (((unsigned char *)self)[0x340] == (unsigned char)0x0) goto LAB_00811798;
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x518), self);
  cocos2d_CustomCommand_init((CustomCommand *)(((unsigned char *)self) + 0x410),*(float *)(((unsigned char *)self) + 0x15c));
  local_90 = (*(unsigned char **)&PTR_vtable_00bc08f8) + 0x10;
  uStack_80 = 0;
  local_88 = (decltype(local_88))lift_load(&PTR_onClear_00bc1fa0, 0, 8);
  local_78 = (RenderTexture *)(self);
  local_70 = (long *)&local_90;
  FUN_004b6af8((long *)(&local_90), (long *)(((unsigned char *)self) + 0x430));
  if (&local_90 == (undefined **)local_70) {
    pcVar5 = (code *)(*(void **)(*local_70 + 0x20));
LAB_00811720:
    lift_fcall((unsigned long)((unsigned long)pcVar5));
  }
  else if (local_70 != (long *)0x0) {
    pcVar5 = (code *)(*(void **)(*local_70 + 0x28));
    goto LAB_00811720;
  }
  cocos2d_Renderer_addCommand(param_1,(RenderCommand *)(((unsigned char *)self) + 0x410));
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x2a0), self);
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x168));
  for (plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x160)); plVar1 != plVar2; plVar1 = plVar1 + 1) {
    plVar4 = (long *)*plVar1;
    if (plVar4 != *(long **)(((unsigned char *)self) + 0x348)) {
      lift_icall((void *)(*plVar4 + 0x348), plVar4,param_1,param_2,param_3);
    }
  }
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x538), self);
LAB_00811798:
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderTexture_draw(0x711668UL, (void *)static_cast<void (*)(RenderTexture *, Renderer *, Mat4 *, uint)>(&cocos2d_RenderTexture_draw));
