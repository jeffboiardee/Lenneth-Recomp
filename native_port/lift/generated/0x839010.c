#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsETC @ 0x839010

/* cocos2d_Configuration_supportsETC() const */

unsigned long __thiscall cocos2d_Configuration_supportsETC(Configuration *self)

{
  return ((unsigned char *)self)[0x15];
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsETC(0x739010UL, (void *)static_cast<unsigned long (*)(Configuration *)>(&cocos2d_Configuration_supportsETC));
