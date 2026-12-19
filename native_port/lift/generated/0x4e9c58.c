#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawFrameBufferTexBegin @ 0x4e9c58

/* XpTexClutMgr_Impl_drawFrameBufferTexBegin(unsigned int) */

void __thiscall XpTexClutMgr_Impl_drawFrameBufferTexBegin(XpTexClutMgr_Impl *self,uint param_1)

{
  if (*(uint *)(((unsigned char *)self) + 0xf4cb4) != param_1) {
    // NOTE: hand-fixed: virtual call self->vtable[0x20/8](self, param_1); Ghidra dropped both arguments (see blr at 0x3e9c8c).
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x20), self, param_1);
  }
  glUseProgram(*(undefined4 *)(((unsigned char *)self) + 0xf4c38));
  glGetError();
  glUniform1i(*(undefined4 *)(((unsigned char *)self) + 0xf4c54),0);
  glGetError();
  glEnableVertexAttribArray(*(undefined4 *)(((unsigned char *)self) + 0xf4c3c));
  glGetError();
  glEnableVertexAttribArray(*(undefined4 *)(((unsigned char *)self) + 0xf4c40));
  glGetError();
  glEnableVertexAttribArray(*(undefined4 *)(((unsigned char *)self) + 0xf4c44));
  glGetError();
  *(undefined8 *)(((unsigned char *)self) + 0xf4cb8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xf4cb0) = *(undefined4 *)(((unsigned char *)self) + 0xf4c38);
  glActiveTexture(0x84c0);
  glGetError();
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_drawFrameBufferTexBegin(0x3e9c58UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *, uint)>(&XpTexClutMgr_Impl_drawFrameBufferTexBegin));
