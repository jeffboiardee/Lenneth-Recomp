#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convDrawTypeToAncho @ 0x4ab5bc

/* FLabel_convDrawTypeToAncho(FLabel::S_FONT_DRAW_TYPE, cocos2d::Vec2&) */

void __thiscall
FLabel_convDrawTypeToAncho(undefined8 param_1,undefined1 param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_TOP_RIGHT_00bc0398, 0, 8);
  switch(param_2) {
  case 0:
    break;
  case 1:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_MIDDLE_RIGHT_00bc4a20, 0, 8);
    break;
  case 2:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_BOTTOM_RIGHT_00bbff28, 0, 8);
    break;
  case 3:
  case 6:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_TOP_LEFT_00bc52e0, 0, 8);
    break;
  case 4:
  case 7:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_MIDDLE_LEFT_00bc31a0, 0, 8);
    break;
  case 5:
  case 8:
    puVar1 = (undefined8 *)lift_load(&PTR_ANCHOR_BOTTOM_LEFT_00bc0660, 0, 8);
    break;
  default:
    goto switchD_004ab5e8_default;
  }
  *param_3 = *puVar1;
switchD_004ab5e8_default:
  return;
}


static lift_fn_register lift_reg_FLabel_convDrawTypeToAncho(0x3ab5bcUL, (void *)static_cast<void (*)(undefined8, undefined1, undefined8 *)>(&FLabel_convDrawTypeToAncho));
