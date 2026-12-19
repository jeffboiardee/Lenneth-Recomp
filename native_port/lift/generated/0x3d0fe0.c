#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Rect @ 0x3d0fe0

void __thiscall lift_c_cocos2d_Rect_Rect__0x3d0fe0(Rect *self);
void __thiscall lift_c_cocos2d_Rect_Rect__0x3d0fe0(Rect *self)

{
  lift_icall((void *)&PTR_Rect_00bbc080, self);
  return;
}


static lift_fn_register lift_reg_lift_c_cocos2d_Rect_Rect__0x3d0fe0(0x2d0fe0UL, reinterpret_cast<void *>(&lift_c_cocos2d_Rect_Rect__0x3d0fe0));
