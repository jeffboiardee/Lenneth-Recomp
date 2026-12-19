#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// applyFBO @ 0x88d428

/* cocos2d_experimental_FrameBuffer_applyFBO() */

void __thiscall cocos2d_experimental_FrameBuffer_applyFBO(FrameBuffer *self)

{
  undefined4 uVar1;
  long *plVar2;
  Texture2D *this_00;
  
  glGetIntegerv(0x8ca6,((unsigned char *)self) + 0x10);
  glBindFramebuffer(0x8d40,*(undefined4 *)(((unsigned char *)self) + 0xc));
  if ((((unsigned char *)self)[0x14] == (unsigned char)0x0) || (((unsigned char *)self)[0x48] != (unsigned char)0x0)) goto LAB_0088d524;
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x38));
  if (*(int *)((long)plVar2 + 0xc) == 1) {
    this_00 = (Texture2D *)lift_icall((void *)(*plVar2 + 0x10), (void *)plVar2);
    uVar1 = (decltype(uVar1))Texture2D_getName(this_00);
    glFramebufferTexture2D(0x8d40,0x8ce0,0xde1,uVar1,0);
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x40));
    if (plVar2 != (long *)0x0) goto LAB_0088d4a0;
LAB_0088d4dc:
    uVar1 = 0;
  }
  else {
    uVar1 = lift_icall((void *)(*plVar2 + 0x18), (void *)plVar2);
    glFramebufferRenderbuffer(0x8d40,0x8ce0,0x8d41,uVar1);
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x40));
    if (plVar2 == (long *)0x0) goto LAB_0088d4dc;
LAB_0088d4a0:
    uVar1 = lift_icall((void *)(*plVar2 + 0x18), (void *)plVar2);
  }
  glFramebufferRenderbuffer(0x8d40,0x8d00,0x8d41,uVar1);
  if (*(long **)(((unsigned char *)self) + 0x40) == (long *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x40) + 0x18), *(long **)(((unsigned char *)self) + 0x40));
  }
  glFramebufferRenderbuffer(0x8d40,0x8d20,0x8d41,uVar1);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x14) = 0x0;
LAB_0088d524:
  glCheckFramebufferStatus(0x8d40);
  return;
}


static lift_fn_register lift_reg_cocos2d_experimental_FrameBuffer_applyFBO(0x78d428UL, (void *)static_cast<void (*)(FrameBuffer *)>(&cocos2d_experimental_FrameBuffer_applyFBO));
