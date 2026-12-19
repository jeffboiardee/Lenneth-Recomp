#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxTextureSize @ 0x838fe8

/* cocos2d_Configuration_getMaxTextureSize() const */

undefined4 __thiscall cocos2d_Configuration_getMaxTextureSize(Configuration *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0xc);
}


static lift_fn_register lift_reg_cocos2d_Configuration_getMaxTextureSize(0x738fe8UL, (void *)static_cast<undefined4 (*)(Configuration *)>(&cocos2d_Configuration_getMaxTextureSize));
