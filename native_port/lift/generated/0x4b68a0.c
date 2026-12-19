#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004b6af8(long *param_1,long *param_2) LIFT_C_LABEL("FUN_004b6af8");
// visit @ 0x4b68a0

/* ScissorNode_visit(cocos2d::Renderer*, cocos2d::Mat4 const&, unsigned int) */

void __thiscall ScissorNode_visit(ScissorNode *self,Renderer *param_1,Mat4 *param_2,uint param_3)

{
  long lVar1;
  code *pcVar2;
  undefined **local_90;
  ScissorNode *pSStack_88;
  long *local_70;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  cocos2d_CustomCommand_init((CustomCommand *)(((unsigned char *)self) + 0x2c0),*(float *)(((unsigned char *)self) + 0x15c));
  local_90 = (undefined **)&PTR_LAB_00b887c8;
  pSStack_88 = (ScissorNode *)(self);
  local_70 = (long *)&local_90;
  FUN_004b6af8((long *)(&local_90), (long *)(((unsigned char *)self) + 0x2e0));
  if (&local_90 == (undefined ***)local_70) {
    pcVar2 = (code *)(*(void **)(*local_70 + 0x20));
LAB_004b692c:
    lift_fcall((unsigned long)((unsigned long)pcVar2));
  }
  else if (local_70 != (long *)0x0) {
    pcVar2 = (code *)(*(void **)(*local_70 + 0x28));
    goto LAB_004b692c;
  }
  cocos2d_Renderer_addCommand(param_1,(RenderCommand *)(((unsigned char *)self) + 0x2c0));
  cocos2d_Node_visit((Node *)self,param_1,param_2,param_3);
  cocos2d_CustomCommand_init((CustomCommand *)(((unsigned char *)self) + 0x310),*(float *)(((unsigned char *)self) + 0x15c));
  local_90 = (undefined **)&PTR_LAB_00b88848;
  local_70 = (long *)&local_90;
  FUN_004b6af8((long *)(&local_90), (long *)(((unsigned char *)self) + 0x330));
  if (&local_90 == (undefined ***)local_70) {
    pcVar2 = (code *)(*(void **)(*local_70 + 0x20));
  }
  else {
    if (local_70 == (long *)0x0) goto LAB_004b69a8;
    pcVar2 = (code *)(*(void **)(*local_70 + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar2));
LAB_004b69a8:
  cocos2d_Renderer_addCommand(param_1,(RenderCommand *)(((unsigned char *)self) + 0x310));
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ScissorNode_visit(0x3b68a0UL, (void *)static_cast<void (*)(ScissorNode *, Renderer *, Mat4 *, uint)>(&ScissorNode_visit));
