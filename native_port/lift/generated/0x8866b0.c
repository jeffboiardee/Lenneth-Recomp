#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getTexture @ 0x8866b0

/* cocos2d_TextureAtlas_getTexture() const */

undefined8 __thiscall cocos2d_TextureAtlas_getTexture(TextureAtlas *self)

{
  return *(undefined8 *)(((unsigned char *)self) + 0x38);
}


static lift_fn_register lift_reg_cocos2d_TextureAtlas_getTexture(0x7866b0UL, (void *)static_cast<undefined8 (*)(TextureAtlas *)>(&cocos2d_TextureAtlas_getTexture));
