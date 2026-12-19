#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// supportsPVRTC @ 0x839008

/* cocos2d_Configuration_supportsPVRTC() const */

unsigned long __thiscall cocos2d_Configuration_supportsPVRTC(Configuration *self)

{
  return ((unsigned char *)self)[0x14];
}


static lift_fn_register lift_reg_cocos2d_Configuration_supportsPVRTC(0x739008UL, (void *)static_cast<unsigned long (*)(Configuration *)>(&cocos2d_Configuration_supportsPVRTC));
