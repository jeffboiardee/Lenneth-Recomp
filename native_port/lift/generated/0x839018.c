#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsS3TC @ 0x839018

/* cocos2d_Configuration_supportsS3TC() const */

unsigned long __thiscall cocos2d_Configuration_supportsS3TC(Configuration *self)

{
  return ((unsigned char *)self)[0x16];
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsS3TC(0x739018UL, (void *)static_cast<unsigned long (*)(Configuration *)>(&cocos2d_Configuration_supportsS3TC));
