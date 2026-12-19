#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithData @ 0x882450

/* cocos2d_Texture2D_initWithData(void const*, long, cocos2d::Texture2D::PixelFormat, int, int,
   cocos2d::Size const&) */

uint cocos2d_Texture2D_initWithData(Texture2D *param_1,undefined8 param_2,undefined4 param_3)

{
  long lVar1;
  uint uVar2;
  undefined8 local_38;
  undefined4 local_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  local_38 = param_2;
  local_30 = param_3;
  uVar2 = (decltype(uVar2))cocos2d_Texture2D_initWithMipmaps(param_1,&local_38,1);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2 & 1;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_initWithData(0x782450UL, (void *)static_cast<uint (*)(Texture2D *, undefined8, undefined4)>(&cocos2d_Texture2D_initWithData));
