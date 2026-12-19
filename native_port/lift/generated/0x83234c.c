#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Rect @ 0x83234c

/* lift_c_cocos2d_Rect_Rect(cocos2d::Vec2 const&, cocos2d::Size const&) */

void __thiscall cocos2d_Rect_Rect__0x83234c(Rect *self,Vec2 *param_1,Size *param_2);
/* lift_c_cocos2d_Rect_Rect(cocos2d::Vec2 const&, cocos2d::Size const&) */

void __thiscall cocos2d_Rect_Rect__0x83234c(Rect *self,Vec2 *param_1,Size *param_2)

{
  undefined8 uVar1;
  
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  uVar1 = *(undefined8 *)param_2;
  *(undefined8 *)self = *(undefined8 *)param_1;
  *(undefined8 *)(((unsigned char *)self) + 8) = uVar1;
  return;
}


static lift_fn_register lift_reg_cocos2d_Rect_Rect__0x83234c(0x73234cUL, reinterpret_cast<void *>(&cocos2d_Rect_Rect__0x83234c));
