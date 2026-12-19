#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearAllFBOs @ 0x88d534

/* cocos2d_experimental_FrameBuffer_clearAllFBOs() */

void cocos2d_experimental_FrameBuffer_clearAllFBOs(void)

{
  long *plVar1;
  long *plVar2;
  long *plVar3;
  long lVar4;
  FrameBuffer *self;
  long *plVar5;
  
  if (*(long **)lift_load(&PTR__frameBuffers_00bc0348, 0, 8) != (long *)((*(unsigned char **)&PTR__frameBuffers_00bc0348) + 8)) {
    plVar1 = (long *)((*(unsigned char **)&PTR__frameBuffers_00bc0348) + 8);
    plVar5 = (long *)(*(long **)lift_load(&PTR__frameBuffers_00bc0348, 0, 8));
    do {
      self = (FrameBuffer *)plVar5[4];
      cocos2d_experimental_FrameBuffer_applyFBO(self);
      glClearColor(*(undefined4 *)(((unsigned char *)self) + 0x18),*(undefined4 *)(((unsigned char *)self) + 0x1c),
                   *(undefined4 *)(((unsigned char *)self) + 0x20),*(undefined4 *)(((unsigned char *)self) + 0x24));
      glClearDepthf(*(undefined4 *)(((unsigned char *)self) + 0x28));
      glClearStencil((long)(char)((unsigned char *)self)[0x2c]);
      glClear(0x4500);
      glBindFramebuffer(0x8d40,*(undefined4 *)(((unsigned char *)self) + 0x10));
      plVar2 = (long *)plVar5[1];
      if ((long *)plVar5[1] == (long *)0x0) {
        plVar2 = (long *)(plVar5 + 2);
        plVar3 = (long *)*plVar2;
        if ((long *)*plVar3 != plVar5) {
          do {
            lVar4 = *plVar2;
            plVar2 = (long *)(lVar4 + 0x10);
            plVar3 = (long *)*plVar2;
          } while (*plVar3 != lVar4);
        }
      }
      else {
        do {
          plVar3 = (long *)(plVar2);
          plVar2 = (long *)*plVar3;
        } while ((long *)*plVar3 != (long *)0x0);
      }
      plVar5 = (long *)(plVar3);
    } while (plVar3 != plVar1);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_experimental_FrameBuffer_clearAllFBOs(0x78d534UL, (void *)static_cast<void (*)()>(&cocos2d_experimental_FrameBuffer_clearAllFBOs));
