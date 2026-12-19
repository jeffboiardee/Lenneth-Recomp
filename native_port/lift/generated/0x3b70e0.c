#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setTexParameters @ 0x3b70e0

void thunk_0x3b70e0(Texture2D *param_1,_TexParams *param_2)

{
  lift_icall((void *)&PTR_setTexParameters_00baf100, param_1, param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3b70e0(0x2b70e0UL, (void *)static_cast<void (*)(Texture2D *, _TexParams *)>(&thunk_0x3b70e0));
