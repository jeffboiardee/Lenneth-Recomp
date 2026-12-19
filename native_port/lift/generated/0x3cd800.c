#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexParameters @ 0x3cd800

void __thiscall thunk_0x3cd800(Texture2D *self,_TexParams *param_1)

{
  lift_icall((void *)&PTR_setTexParameters_00bba490, self, param_1);
  return;
}


static lift_fn_register lift_reg_thunk_0x3cd800(0x2cd800UL, (void *)static_cast<void (*)(Texture2D *, _TexParams *)>(&thunk_0x3cd800));
