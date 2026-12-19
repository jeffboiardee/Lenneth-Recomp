#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4B @ 0x8600d0

/* cocos2d_Color4B_Color4B(cocos2d::Color4F const&) */

void __thiscall cocos2d_Color4B_Color4B(Color4B *self,Color4F *param_1)

{
  (*(unsigned char *)self) = SUB41((int)(*(float *)param_1 * 255.0),0);
  ((unsigned char *)self)[1] = SUB41((int)(*(float *)(((unsigned char *)param_1) + 4) * 255.0),0);
  ((unsigned char *)self)[2] = SUB41((int)(*(float *)(((unsigned char *)param_1) + 8) * 255.0),0);
  ((unsigned char *)self)[3] = SUB41((int)(*(float *)(((unsigned char *)param_1) + 0xc) * 255.0),0);
  return;
}

static lift_fn_register lift_reg_cocos2d_Color4B_Color4B_7600d0(0x7600d0UL, (void *)static_cast<void (*)(Color4B *, Color4F *)>(&cocos2d_Color4B_Color4B));
