#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawEnd @ 0x4e7e74

/* XpTexClutMgr_Impl_drawEnd() */

void __thiscall XpTexClutMgr_Impl_drawEnd(XpTexClutMgr_Impl *self)

{
  bool bVar1;
  XpTexClutMgr_Impl *pXVar2;
  ulong uVar3;
  XpTexClutMgr_Impl *pXVar4;
  XpTexClutMgr_Impl *pXVar5;
  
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
  glBindBuffer(0x8892,0);
  glGetError();
  glActiveTexture(0x84c1);
  glGetError();
  glBindTexture(0xde1,*(undefined4 *)(((unsigned char *)self) + 0xf4cc8));
  glGetError();
  glActiveTexture(0x84c0);
  glGetError();
  glBindTexture(0xde1,*(undefined4 *)(((unsigned char *)self) + 0xf4cc4));
  glGetError();
  glUseProgram(0);
  glGetError();
  *(undefined8 *)(((unsigned char *)self) + 0xf4cb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf4cb0) = 0;
  uVar3 = 0;
  pXVar4 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)self) + 0xf4c20));
  while ((unsigned char *)pXVar4 != ((unsigned char *)self) + 0xf4c18) {
    pXVar5 = (XpTexClutMgr_Impl *)(*(XpTexClutMgr_Impl **)(((unsigned char *)pXVar4) + 8));
    if (0xf < uVar3) {
      pXVar2 = (XpTexClutMgr_Impl *)(((unsigned char *)pXVar4) + 0x2c);
      if (*(int *)pXVar2 != 0) {
        glDeleteTextures(1,pXVar2);
        glGetError();
        *(int *)pXVar2 = 0;
      }
    }
    if ((0x270 < uVar3 >> 3) ||
       (bVar1 = pXVar4 == pXVar5, uVar3 = uVar3 + 1, pXVar4 = (XpTexClutMgr_Impl *)(pXVar5, bVar1)) break);
  }
  glBindFramebuffer(0x8d40,*(undefined4 *)(((unsigned char *)self) + 0xf4cc0));
  glGetError();
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_drawEnd(0x3e7e74UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_drawEnd));
