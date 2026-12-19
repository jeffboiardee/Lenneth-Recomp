#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// cocos2dVersion @ 0x3cb910

void __thiscall thunk_0x3cb910(cocos2d_Self *self)

{
  lift_icall((void *)&PTR_cocos2dVersion_00bb9518, self);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cb910(0x2cb910UL, (void *)static_cast<void (*)(cocos2d_Self *)>(&thunk_0x3cb910));
