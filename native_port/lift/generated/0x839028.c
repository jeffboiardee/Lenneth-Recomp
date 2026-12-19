#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsBGRA8888 @ 0x839028

/* cocos2d_Configuration_supportsBGRA8888() const */

unsigned long __thiscall cocos2d_Configuration_supportsBGRA8888(Configuration *self)

{
  return ((unsigned char *)self)[0x19];
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsBGRA8888(0x739028UL, (void *)static_cast<unsigned long (*)(Configuration *)>(&cocos2d_Configuration_supportsBGRA8888));
