#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_008134e0 @ 0x8134e0

bool FUN_008134e0(Camera *param_1,Camera *param_2) LIFT_C_LABEL("FUN_008134e0");
bool FUN_008134e0(Camera *param_1,Camera *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = cocos2d_Camera_getRenderOrder(param_1);
  iVar2 = cocos2d_Camera_getRenderOrder(param_2);
  return iVar1 < iVar2;
}


static lift_fn_register lift_reg_FUN_008134e0(0x7134e0UL, (void *)static_cast<bool (*)(Camera *, Camera *)>(&FUN_008134e0));
