#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void * FUN_00895e18(void *param_1,undefined8 *param_2,undefined4 param_3) LIFT_C_LABEL("FUN_00895e18");
// unzOpen @ 0x89686c

/* cocos2d_unzOpen(char const*) */

void cocos2d_unzOpen(char *param_1)

{
  FUN_00895e18((void *)(param_1), (undefined8 *)(0), (undefined4)(0));
  return;
}


static lift_fn_register lift_reg_cocos2d_unzOpen(0x79686cUL, (void *)static_cast<void (*)(char *)>(&cocos2d_unzOpen));
