#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getName @ 0x882364

/* cocos2d_Texture2D_getName() const */

undefined4 __thiscall cocos2d_Texture2D_getName(Texture2D *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x18);
}


static lift_fn_register lift_reg_cocos2d_Texture2D_getName(0x782364UL, (void *)static_cast<undefined4 (*)(Texture2D *)>(&cocos2d_Texture2D_getName));
