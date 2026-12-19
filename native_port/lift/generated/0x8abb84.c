#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cocos2dVersion @ 0x8abb84

/* cocos2d_cocos2dVersion() */

char * __thiscall cocos2d_cocos2dVersion(cocos2d_Self *self)

{
  return "cocos2d-x-3.13.1";
}


static lift_fn_register lift_reg_cocos2d_cocos2dVersion(0x7abb84UL, (void *)static_cast<char * (*)(cocos2d_Self *)>(&cocos2d_cocos2dVersion));
