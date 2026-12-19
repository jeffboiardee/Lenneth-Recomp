#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Color4F @ 0x86033c

/* cocos2d_Color4F_Color4F() */

void __thiscall cocos2d_Color4F_Color4F(Color4F *self)

{
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_Color4F_Color4F(0x76033cUL, (void *)static_cast<void (*)(Color4F *)>(&cocos2d_Color4F_Color4F));
