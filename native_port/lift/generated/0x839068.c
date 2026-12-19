#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxSupportSpotLightInShader @ 0x839068

/* cocos2d_Configuration_getMaxSupportSpotLightInShader() const */

undefined4 __thiscall cocos2d_Configuration_getMaxSupportSpotLightInShader(Configuration *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x38);
}


static lift_fn_register lift_reg_cocos2d_Configuration_getMaxSupportSpotLightInShader(0x739068UL, (void *)static_cast<undefined4 (*)(Configuration *)>(&cocos2d_Configuration_getMaxSupportSpotLightInShader));
