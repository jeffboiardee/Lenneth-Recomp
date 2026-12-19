#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// blendFunc @ 0x3bf410

void thunk_0x3bf410(uint param_1,uint param_2)

{
  lift_icall((void *)&PTR_blendFunc_00bb3298, param_1,param_2);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bf410(0x2bf410UL, (void *)static_cast<void (*)(uint, uint)>(&thunk_0x3bf410));
