#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxSupportDirLightInShader @ 0x839058

/* cocos2d_Configuration_getMaxSupportDirLightInShader() const */

undefined4 __thiscall cocos2d_Configuration_getMaxSupportDirLightInShader(Configuration *self)

{
  return *(undefined4 *)(((unsigned char *)self) + 0x30);
}


static lift_fn_register lift_reg_cocos2d_Configuration_getMaxSupportDirLightInShader(0x739058UL, (void *)static_cast<undefined4 (*)(Configuration *)>(&cocos2d_Configuration_getMaxSupportDirLightInShader));
