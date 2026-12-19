#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsNPOT @ 0x839000

/* cocos2d_Configuration_supportsNPOT() const */

unsigned long __thiscall cocos2d_Configuration_supportsNPOT(Configuration *self)

{
  return ((unsigned char *)self)[0x18];
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsNPOT(0x739000UL, (void *)static_cast<unsigned long (*)(Configuration *)>(&cocos2d_Configuration_supportsNPOT));
