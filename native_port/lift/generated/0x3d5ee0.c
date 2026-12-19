#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxSupportPointLightInShader @ 0x3d5ee0

void __thiscall thunk_0x3d5ee0(Configuration *self)

{
  lift_icall((void *)&PTR_getMaxSupportPointLightInShader_00bbe800, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3d5ee0(0x2d5ee0UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3d5ee0));
