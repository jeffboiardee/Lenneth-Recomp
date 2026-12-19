#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMaxSupportSpotLightInShader @ 0x3be380

void __thiscall thunk_0x3be380(Configuration *self)

{
  lift_icall((void *)&PTR_getMaxSupportSpotLightInShader_00bb2a50, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3be380(0x2be380UL, (void *)static_cast<void (*)(Configuration *)>(&thunk_0x3be380));
