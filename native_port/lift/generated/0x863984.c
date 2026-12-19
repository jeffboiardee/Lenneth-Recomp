#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ccNextPOT @ 0x863984

/* cocos2d_ccNextPOT(int) */

int cocos2d_ccNextPOT(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 - 1U | (int)(param_1 - 1U) >> 1;
  uVar1 = uVar1 | (int)uVar1 >> 2;
  uVar1 = uVar1 | (int)uVar1 >> 4;
  uVar1 = uVar1 | (int)uVar1 >> 8;
  return (uVar1 | (int)uVar1 >> 0x10) + 1;
}


static lift_fn_register lift_reg_cocos2d_ccNextPOT(0x763984UL, (void *)static_cast<int (*)(int)>(&cocos2d_ccNextPOT));
