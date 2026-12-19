#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getDescription @ 0x816d08

/* cocos2d_Sprite_getDescription() const */

void __thiscall cocos2d_Sprite_getDescription(Sprite *self)

{
  Texture2D *this_00;
  ulong uVar1;
  
  if (*(long *)(((unsigned char *)self) + 0x2d8) == 0) {
    this_00 = (Texture2D *)(*(Texture2D **)(((unsigned char *)self) + 0x330));
  }
  else {
    this_00 = (Texture2D *)
              cocos2d_TextureAtlas_getTexture(*(TextureAtlas **)(*(long *)(((unsigned char *)self) + 0x2d8) + 0x2c8));
  }
  uVar1 = (decltype(uVar1))cocos2d_Texture2D_getName(this_00);
  cocos2d_StringUtils_format("<Sprite | Tag = %d, TextureID = %d>",(ulong)*(uint *)(((unsigned char *)self) + 0x188),
                      uVar1 & 0xffffffff);
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_getDescription(0x716d08UL, (void *)static_cast<void (*)(Sprite *)>(&cocos2d_Sprite_getDescription));
