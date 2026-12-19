#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawQuads @ 0x8877a0

/* cocos2d_TextureAtlas_drawQuads() */

void __thiscall cocos2d_TextureAtlas_drawQuads__0x8877a0(TextureAtlas *self)

{
  cocos2d_TextureAtlas_drawNumberOfQuads(self,*(long *)(((unsigned char *)self) + 0x28),0);
  return;
}


static lift_fn_register lift_reg_cocos2d_TextureAtlas_drawQuads(0x7877a0UL, (void *)static_cast<void (*)(TextureAtlas *)>(&cocos2d_TextureAtlas_drawQuads__0x8877a0));
