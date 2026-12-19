#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxSupportDirLightInShader @ 0x3c3b50

void __thiscall thunk_0x3c3b50(Configuration *self)

{
  lift_icall((void *)&PTR_getMaxSupportDirLightInShader_00bb5638, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3c3b50(0x2c3b50UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3c3b50));
