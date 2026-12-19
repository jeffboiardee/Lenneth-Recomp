#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxSupportPointLightInShader @ 0x839060

/* cocos2d_Configuration_getMaxSupportPointLightInShader() const */

undefined4 __thiscall cocos2d_Configuration_getMaxSupportPointLightInShader(Configuration *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x34);
}


static lift_fn_register lift_reg_cocos2d_Configuration_getMaxSupportPointLightInShader(0x739060UL, (void *)static_cast<undefined4 (*)(Configuration *)>(&cocos2d_Configuration_getMaxSupportPointLightInShader));
