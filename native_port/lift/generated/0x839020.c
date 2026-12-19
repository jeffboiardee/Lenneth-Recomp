#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsATITC @ 0x839020

/* cocos2d_Configuration_supportsATITC() const */

unsigned long __thiscall cocos2d_Configuration_supportsATITC(Configuration *self)

{
  return ((unsigned char *)self)[0x17];
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsATITC(0x739020UL, (void *)static_cast<unsigned long (*)(Configuration *)>(&cocos2d_Configuration_supportsATITC));
