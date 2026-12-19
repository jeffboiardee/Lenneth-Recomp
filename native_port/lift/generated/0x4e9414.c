#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawPrimNotex @ 0x4e9414

/* XpTexClutMgr_Impl_drawPrimNotex(unsigned int, unsigned int) */

void __thiscall XpTexClutMgr_Impl_drawPrimNotex(XpTexClutMgr_Impl *self,uint param_1,uint param_2)

{
  undefined8 uVar1;
  
  if ((param_2 != 0) && (*(undefined8 *)(((unsigned char *)self) + 0xf4c6c) = 0, param_2 != 1)) {
    *(undefined8 *)(((unsigned char *)self) + 0xf4c80) = lift_load(&DAT_009e36c0, 0, 8);
    if (2 < param_2) {
      *(undefined8 *)(((unsigned char *)self) + 0xf4c94) = lift_load(&DAT_009c93c0, 0, 8);
      if (param_2 != 3) {
        uVar1 = (decltype(uVar1))NEON_fmov(0x3f800000,4);
        *(undefined8 *)(((unsigned char *)self) + 0xf4ca8) = uVar1;
      }
    }
  }
  glBindBuffer(0x8892,*(undefined4 *)(((unsigned char *)self) + 0xf4c5c));
  glGetError();
  glBufferData(0x8892,0x50,((unsigned char *)self) + 0xf4c60,0x88e0);
  glGetError();
  glVertexAttribPointer(*(undefined4 *)(((unsigned char *)self) + 0xf4c3c),2,0x1406,0,0x14,0);
  glGetError();
  glVertexAttribPointer(*(undefined4 *)(((unsigned char *)self) + 0xf4c40),4,0x1401,1,0x14,8);
  glGetError();
  glVertexAttribPointer(*(undefined4 *)(((unsigned char *)self) + 0xf4c44),2,0x1406,0,0x14,0xc);
  glGetError();
  if (param_2 != 0) {
    glDrawArrays(param_1,0,param_2);
    glGetError();
  }
  glBindBuffer(0x8892,0);
  glGetError();
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_drawPrimNotex(0x3e9414UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *, uint, uint)>(&XpTexClutMgr_Impl_drawPrimNotex));
