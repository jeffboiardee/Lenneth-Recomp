#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// hasPremultipliedAlpha @ 0x882448

/* cocos2d_Texture2D_hasPremultipliedAlpha() const */

unsigned long __thiscall cocos2d_Texture2D_hasPremultipliedAlpha__0x882448(Texture2D *self)

{
  return ((unsigned char *)self)[0x2c];
}


static lift_fn_register lift_reg_cocos2d_Texture2D_hasPremultipliedAlpha(0x782448UL, (void *)static_cast<unsigned long (*)(Texture2D *)>(&cocos2d_Texture2D_hasPremultipliedAlpha__0x882448));
