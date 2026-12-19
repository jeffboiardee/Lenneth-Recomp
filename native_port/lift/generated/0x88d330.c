#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getOrCreateDefaultFBO @ 0x88d330

/* cocos2d_experimental_FrameBuffer_getOrCreateDefaultFBO(cocos2d::GLView*) */

FrameBuffer * cocos2d_experimental_FrameBuffer_getOrCreateDefaultFBO(GLView *param_1)

{
  long lVar1;
  undefined *puVar2;
  FrameBuffer *self;
  undefined4 local_3c;
  long local_38;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR__defaultFBO_00bc3f20, 0, 8);
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  self = (FrameBuffer *)(*(FrameBuffer **)lift_load(&PTR__defaultFBO_00bc3f20, 0, 8));
  if (self == (FrameBuffer *)0x0) {
    self = (FrameBuffer *)(lift_new(0x58));
    if (self != (FrameBuffer *)0x0) {
                    /* try { // try from 0088d37c to 0088d383 has its CatchHandler @ 0088d3f4 */
      cocos2d_experimental_FrameBuffer_FrameBuffer(self);
      if (param_1 == (GLView *)0x0) {
        lift_icall((void *)(*(long *)((unsigned char *)self) + 8), self);
        self = (FrameBuffer *)0x0;
      }
      else {
        glGetIntegerv(0x8ca6,&local_3c);
        *(undefined4 *)(((unsigned char *)self) + 0xc) = local_3c;
        cocos2d_Ref_autorelease((Ref *)self);
        *(unsigned char *)((char *)((unsigned char *)self) + 0x48) = 0x1;
      }
    }
    *(FrameBuffer **)puVar2 = self;
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return self;
}


static lift_fn_register lift_reg_cocos2d_experimental_FrameBuffer_getOrCreateDefaultFBO(0x78d330UL, (void *)static_cast<FrameBuffer * (*)(GLView *)>(&cocos2d_experimental_FrameBuffer_getOrCreateDefaultFBO));
