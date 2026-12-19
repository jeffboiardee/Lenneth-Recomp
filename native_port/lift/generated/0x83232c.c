#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Rect @ 0x83232c

/* lift_c_cocos2d_Rect_Rect() */

void __thiscall cocos2d_Rect_Rect(Rect *self) LIFT_C_LABEL("cocos2d_Rect_Rect");
/* lift_c_cocos2d_Rect_Rect() */

void __thiscall cocos2d_Rect_Rect(Rect *self)

{
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  return;
}


