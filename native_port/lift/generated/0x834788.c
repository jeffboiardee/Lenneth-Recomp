#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Quaternion @ 0x834788

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* cocos2d_Quaternion_Quaternion() */

void __thiscall cocos2d_Quaternion_Quaternion(Quaternion *self)

{
  undefined8 uVar1;
  
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009c7340, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 8) = lift_load(&_UNK_009c7348, 0, 8);
  *(undefined8 *)self = uVar1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Quaternion_Quaternion(0x734788UL, (void *)static_cast<void (*)(Quaternion *)>(&cocos2d_Quaternion_Quaternion));
