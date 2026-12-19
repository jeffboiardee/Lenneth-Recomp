#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~RenderTexture @ 0x80fb18

/* cocos2d_RenderTexture_dtor() */

void __thiscall cocos2d_RenderTexture_dtor(RenderTexture *self)

{
  RenderTexture *pRVar1;
  code *pcVar2;
  
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc5fe0) + 0x10;
  if (*(Ref **)(((unsigned char *)self) + 0x348) != (Ref *)0x0) {
                    /* try { // try from 0080fb40 to 0080fb83 has its CatchHandler @ 0080fc30 */
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x348));
  }
  if (*(Ref **)(((unsigned char *)self) + 0x310) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x310));
  }
  glDeleteFramebuffers(1,((unsigned char *)self) + 0x2f4);
  if (*(int *)(((unsigned char *)self) + 0x2f8) != 0) {
    glDeleteRenderbuffers(1,((unsigned char *)self) + 0x2f8);
  }
  if (*(int *)(((unsigned char *)self) + 0x2fc) != 0) {
    glDeleteRenderbuffers(1,((unsigned char *)self) + 0x2fc);
  }
  if (*(long **)(((unsigned char *)self) + 0x318) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x318) + 8), *(long **)(((unsigned char *)self) + 0x318));
  }
  *(undefined8 *)(((unsigned char *)self) + 0x318) = 0;
  cocos2d_Mat4_dtor((Mat4 *)(((unsigned char *)self) + 0x640));
  cocos2d_Mat4_dtor((Mat4 *)(((unsigned char *)self) + 0x600));
  cocos2d_Mat4_dtor((Mat4 *)(((unsigned char *)self) + 0x5c0));
  cocos2d_Mat4_dtor((Mat4 *)(((unsigned char *)self) + 0x580));
  pRVar1 = (RenderTexture *)(*(RenderTexture **)(((unsigned char *)self) + 0x570));
  if ((void *)(((unsigned char *)self) + 0x550) == (void *)pRVar1) {
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pRVar1) + 0x20));
  }
  else {
    if (pRVar1 == (RenderTexture *)0x0) goto LAB_0080fbe8;
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pRVar1) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar2));
LAB_0080fbe8:
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x500));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x4b0));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x460));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x410));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x3c0));
  cocos2d_CustomCommand_dtor((CustomCommand *)(((unsigned char *)self) + 0x370));
  cocos2d_GroupCommand_dtor((GroupCommand *)(((unsigned char *)self) + 0x350));
  cocos2d_Node_dtor((Node *)self);
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderTexture_dtor_70fb18(0x70fb18UL, (void *)static_cast<void (*)(RenderTexture *)>(&cocos2d_RenderTexture_dtor));
